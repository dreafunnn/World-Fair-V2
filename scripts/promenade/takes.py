"""Optional raw take generation with LTX-2.3 / MLX (0.19.3) on Apple silicon.
Use local dgrauet/ltx-2.3-mlx-q4 and mlx-community/gemma-3-12b-it-4bit packs.
The master is built from finished takes, so this step is optional.
"""
import argparse,json,os,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
os.chdir(ROOT)
WORK=Path('assets/scratch/promenade')
WORK.mkdir(parents=True,exist_ok=True)
TAKES=json.loads(Path('src/promenade/takes.json').read_text())
ap=argparse.ArgumentParser()
ap.add_argument('--model',required=True)
ap.add_argument('--gemma',required=True)
ap.add_argument('shots',nargs='*')
opts=ap.parse_args()
os.environ.update(HF_HUB_OFFLINE='1',TRANSFORMERS_OFFLINE='1',HF_HUB_DISABLE_TELEMETRY='1',PYTHONUNBUFFERED='1')
os.environ.setdefault('LTX2_VAE_DECODE_BUDGET_GB','16')
for shot in opts.shots or TAKES:
    v=TAKES[shot]
    target=WORK/f'take-{shot}.mp4'
    if target.is_file():
        print(f'{target} already exists',flush=True)
        continue
    tic=time.monotonic()
    if not Path(v['source']).is_file() and shot=='01':
        subprocess.run(['bash','scripts/promenade/blocking.sh'],check=True)
    a,b=v['steps']
    w,h=v['size']
    print('Starting',shot,time.ctime(),flush=True)
    cmd=['ltx-2-mlx','generate','--model',opts.model,'--gemma',opts.gemma,'--distilled','--no-audio',
         '--stage1-steps',str(a),'--stage2-steps',str(b),'--frame-rate','24','-f',str(v['frames']),
         '-W',str(w),'-H',str(h),'--seed',str(v['seed']),'--image',v['source'],'0','1.0','auto','0']
    if 'last' in v:
        cmd+=['--image',v['last'],'last',str(v.get('strength',.85)),'guide','0']
    temp=target.with_suffix('.work.mp4')
    cmd+=['--prompt',v['prompt'],'-o',str(temp)]
    with open(target.with_suffix('.log'),'w') as log:
        subprocess.run(cmd,stdout=log,stderr=subprocess.STDOUT,check=True)
    temp.replace(target)
    print('Finished',target,round(time.monotonic()-tic,1),'seconds',flush=True)
