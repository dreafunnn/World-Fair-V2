"""Estimate per-view relative inverse depth. White is nearest to the camera.

Depth Anything V2 Small by Lihe Yang et al., Apache 2.0.
https://huggingface.co/depth-anything/Depth-Anything-V2-Small
ONNX Community export, https://huggingface.co/onnx-community/depth-anything-v2-small-ONNX

Run from the project root. Install numpy, pillow and onnxruntime in a virtualenv.
Download both model.onnx and model.onnx_data from MODEL_URL to the same directory.
Run python scripts/depth/estimate.py --model /path/to/model.onnx
Pass optional file names such as 01.png 03.png to process individual views.
"""

import argparse
import hashlib
from pathlib import Path
from time import monotonic

import numpy as np
import onnxruntime as ort
from PIL import Image


MODEL_URL = (
    "https://huggingface.co/onnx-community/depth-anything-v2-small-ONNX/"
    "resolve/c3b67641fd837b2368757101311e5d21e511441e/onnx/"
)
SHA256 = {
    "model.onnx": "345f249eda90f33e0548890f2fe1e89662c1dbb5a8b7c10a50492558f65e85a3",
    "model.onnx_data": "c4fba31e921953367d8c5348b92296b2bf41f9cef9745ffaca01e2b1653e6d08",
}
MEAN = np.array([0.485, 0.456, 0.406], dtype=np.float32)
STD = np.array([0.229, 0.224, 0.225], dtype=np.float32)


def load_model(path: Path):
    for name, expected in SHA256.items():
        file = path if name == "model.onnx" else path.with_name(name)
        with file.open("rb") as stream:
            actual = hashlib.file_digest(stream, "sha256").hexdigest()
        if actual != expected:
            raise ValueError(f"Check {file} against {MODEL_URL}{name}")
    ort.disable_telemetry_events()
    opts = ort.SessionOptions()
    opts.intra_op_num_threads = 4
    opts.inter_op_num_threads = 1
    return ort.InferenceSession(str(path), sess_options=opts, providers=["CPUExecutionProvider"])


def estimate(session, source: Path, target: Path):
    # The ViT takes 14-pixel patches. Match the original model's short side.
    t0 = monotonic()
    with Image.open(source) as im:
        size = im.size
        scale = 518 / min(size)
        network_size = tuple(14 * round(side * scale / 14) for side in size)
        rgb = im.convert("RGB").resize(network_size, Image.Resampling.BICUBIC)
        pixels = np.asarray(rgb, dtype=np.float32) / 255.0
    tensor = np.ascontiguousarray(((pixels - MEAN) / STD).transpose(2, 0, 1)[None, ...])
    output = session.run(None, {session.get_inputs()[0].name: tensor})[0]
    raw = np.squeeze(output).astype(np.float32)
    if raw.ndim != 2 or not np.isfinite(raw).all():
        raise ValueError(f"Unexpected depth output for {source}")
    depth = np.asarray(Image.fromarray(raw).resize(size, Image.Resampling.BICUBIC))
    # Trim isolated bright/dark pixels without flattening narrow foreground objects.
    low, high = np.percentile(depth, [0.1, 99.9])
    if high <= low:
        raise ValueError(f"No depth variation in {source}")
    norm = np.clip((depth - np.float32(low)) / np.float32(high - low), 0, 1)
    values = np.rint(norm * 65535).astype(np.uint16)
    tmp = target.with_suffix(".png.v2tmp")
    Image.fromarray(values).save(tmp, format="PNG", compress_level=3)
    tmp.replace(target)
    print(f"{target}  {size[0]}x{size[1]}  16-bit  {monotonic()-t0:.2f}s", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--model", type=Path, required=True)
    parser.add_argument("--input-dir", type=Path, default=Path("assets/generated/views"))
    parser.add_argument("--output-dir", type=Path, default=Path("assets/generated/depth"))
    parser.add_argument("files", nargs="*", help="PNG basenames under --input-dir")
    args = parser.parse_args()
    if args.input_dir.resolve() == args.output_dir.resolve():
        parser.error("Input and output directories must differ")
    if any(Path(f).name != f or not f.lower().endswith(".png") for f in args.files):
        parser.error("Provide PNG basenames only")
    sources = [args.input_dir / f for f in args.files] or sorted(args.input_dir.glob("*.png"))
    if not sources:
        parser.error(f"No PNG files in {args.input_dir}")
    args.output_dir.mkdir(parents=True, exist_ok=True)
    session = load_model(args.model)
    for source in sources:
        estimate(session, source, args.output_dir / source.name)


if __name__ == "__main__":
    main()
