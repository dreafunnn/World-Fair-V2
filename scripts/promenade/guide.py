"""Combine the new opening and archive photographs with the eight original stops."""
from base64 import b64encode
from pathlib import Path
from html import escape
import re, subprocess
import argparse

parser=argparse.ArgumentParser()
parser.add_argument('--preview',action='store_true',help='test the page layout against version 3')
args=parser.parse_args()
movie='ride.mp4' if args.preview else 'promenade.mp4'
guide=Path('src/glide/field-guide.html').read_text()
def jpeg(data):
    return 'data:image/jpeg;base64,'+b64encode(data).decode('ascii')
def frame(t):
    return jpeg(subprocess.check_output(['ffmpeg','-loglevel','error','-ss',str(t),'-i','out/'+movie,
      '-vf','scale=960:540:flags=lanczos','-frames:v','1','-q:v','4','-f','image2pipe','-vcodec','mjpeg','-']))
# Refresh the only previously illustrated scene that changed in the fourth edition.
pair=list(re.finditer('data:image/jpeg;base64,[A-Za-z0-9+/=]+',guide))[1]
guide=guide[:pair.start()]+frame(16.65)+guide[pair.end():]
guide=guide.replace('The path of our flight and our distance from the braziers are imagined.',
    'Two angles show the poolside path. The visitors, their clothing and their movements are imagined.')
guide=guide.replace('Reconstruction at 0:18','Reconstruction at 0:16')
guide=guide.replace('ride.mp4',movie).replace('eight views','eleven views')
guide=guide.replace('Follow the film from a sunlit courtyard to the same pool after dark.',
                     'Follow the film from the South Gardens to the lights of the Court of the Ages.')
guide=re.sub(r'<span class="number">(\d+)</span>',lambda m:f'<span class="number">{int(m[1])+3:02}</span>',guide)
guide=guide.replace('<li><a href="#court">','<li><a href="#gardens"><b>0:00</b> South Gardens</a></li>\n    <li><a href="#court">')
guide=guide.replace('[[16.3,20.8]', '[[0,4.48],[4.5,8.48],[8.5,15.98],[16,20.98]')
guide=guide.replace('[21.2,35.8]','[21,28.48]')
def stop(num,key,name,span,t,src,w,h,alt,remote,credit,reference,animation,view):
    photo=jpeg(Path('assets/imported',src+'-1915.jpg').read_bytes())
    href='https://commons.wikimedia.org/wiki/File:'+remote+'.jpg'
    return f'''
    <section id="{key}" aria-labelledby="title-{key}">
      <div class="wrap">
        <div class="head">
          <span class="number">{num:02}</span><h2 id="title-{key}">{escape(name)}</h2>
          <span class="time">{span}</span>
        </div>
        <div class="views" style="--cols:{w/h:.5f}fr 1.77778fr">
          <figure>
            <img width="{w}" height="{h}" alt="{escape(alt)}" src="{photo}">
            <figcaption><span class="mark">Archive</span> <a href="{href}" target="_blank" rel="noopener noreferrer">{escape(credit)}</a></figcaption>
          </figure>
          <figure>
            <img width="960" height="540" alt="{escape(view)}" src="{frame(t)}">
            <figcaption><span class="mark film">Film</span> Reconstruction at 0:{int(t):02}</figcaption>
          </figure>
        </div>
        <div class="notes">
          <div><h3 class="mark">Documented</h3><p>{reference}</p></div>
          <div><h3 class="mark film">Reconstructed</h3><p>{animation}</p></div>
        </div>
      </div>
    </section>'''
opening=stop(1,'gardens','The South Gardens','0:00–0:04.5',1.1,'avenue-of-palms',1458,909,
    'The pointed Tower of Jewels rises beyond tall palms and a path busy with visitors.',
    'Tower_jewels_avenue_palms','Avenue of Palms · 1915',
    'Look for the globe at the top of the Tower of Jewels. In this view along the Avenue of Palms, the fronds hide much of the arch below it.',
    'We approach from the gardens, with the tower ahead. The two women in straw hats are imagined visitors. Look for them again outside the canal exhibition.',
    'Two visitors in straw hats walk through the gardens below the Tower of Jewels.')
opening+=stop(2,'energy','The Fountain of Energy','0:04.5–0:08.5',5.0,'fountain-of-energy',421,597,
    'A rider stands above a globe in front of the tower, with jets of water around the base.',
    'Fountain_of_Energy_and_Tower_of_Jewels_1915','Cardinell-Vincent Co. · 1915',
    'In this 1915 print, A. Stirling Calder’s rider and globe stand just to the right of the great arch by architect Thomas Hastings.',
    'The camera moves close to the spray. The bronze details, the water’s color and the movement of the crowd are interpretations of the photograph.',
    'Sunlight catches the jets of water beside the globe and the arched passage.')
opening+=stop(3,'universe','The Court of the Universe','0:08.5–0:16',12.4,'arch-of-the-rising-sun',968,745,
    'An illuminated monumental arch and a high fountain reflected in the pool after dark.',
    'Willard_Worden,_Arch_of_the_Rising_Sun_at_Night,_Panama-Pacific_International_Exposition,_1915',
    'Willard Worden · Arch of the Rising Sun at Night, 1915',
    'See how the colonnade curves around the water toward the arch on the right. Willard Worden photographed the court after dark.',
    'We pass under the Tower of Jewels before seeing this court in daylight. The positions of passersby, colors and route across the water are imagined.',
    'The high fountain and the court’s curved arcade in daylight.')
guide=guide.replace('<main>','<main>'+opening)
assert guide.count('<section ')==11
dest=Path('assets/scratch/promenade' if args.preview else 'src/promenade')/'field-guide.html'
if args.preview: guide=guide.replace('../../out/','../../../out/')
dest.write_text(guide)
