"""Update the local, illustrated research companion for the camera edit."""
from pathlib import Path
from base64 import b64encode
import subprocess
import re
movie=Path("out/ride.mp4")
source=Path("src/flight/field-guide.html").read_text()
source=source.replace("extended.mp4","ride.mp4").replace("the extended film","the new film")
source=source.replace("0:52–0:57","0:52–0:56.5").replace("0:57–1:02","0:56.5–1:02").replace("[52.28,56.8],[57.2,61.72]","[52.11,56.4],[56.55,61.92]")
source=source.replace("beside the AI reconstruction","beside the digital reconstruction")
source=source.replace("The changing reflections and the pace of the walk are imagined.","The path of our flight and our distance from the braziers are imagined.")
source=source.replace("The photograph looks down on the paths and planting beds. The film imagines how the filtered light would have felt among the leaves.",'The camera climbs from the garden toward the roof. The <a href="https://archive.org/details/storyofexpositio02todd/page/23/mode/1up" target="_blank" rel="noopener noreferrer">24 ribs and 11 horizontal rings</a> follow Todd’s account. The planting and decoration overhead are approximate.')
source=source.replace('Its exact path and speed are estimates.', 'At 0:31 the camera drops into the model for a view of the ship from the side. The ship’s fittings, speed and path are estimates.')
source=source.replace('The images work offline.', 'The new ride combines computer animation and locally generated video. The images work offline.')
def frame(t,w):
    data=subprocess.check_output(['ffmpeg','-loglevel','error','-ss',str(t),'-i',str(movie),'-vf',f'scale={w}:-2:flags=lanczos','-frames:v','1','-q:v','5','-f','image2pipe','-vcodec','mjpeg','-'])
    return 'data:image/jpeg;base64,'+b64encode(data).decode()
# Retain every historical scan and replace just the new film stills.
moments={1:18.23,3:22.37,4:26.51,6:29.95,8:37.72,10:42.21,11:48.4,13:54.71,15:57.77,17:76.61}
imgs=list(re.finditer('data:image/jpeg;base64,[A-Za-z0-9+/=]+',source))
assert len(imgs)==18
for i,t in reversed(list(moments.items())):
    match=imgs[i]
    source=source[:match.start()]+frame(t,640 if i in (4,11) else 960)+source[match.end():]
times=iter([18,22,29,37,42,54,57,76])
def stamp(m):
    t=next(times)
    return f'Reconstruction at {t//60}:{t%60:02}'
source=re.sub(r'Reconstruction at [01]:[0-9][0-9]',stamp,source)
Path('src/glide/field-guide.html').write_text(source)
