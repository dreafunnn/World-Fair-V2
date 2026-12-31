# World Fair V2

**San Francisco, 1915** · A two-minute tour of the Panama-Pacific International Exposition using motion pictures and photographs of the fair.

[Watch with the field guide](https://dreafunnn.github.io/World-Fair-V2/) · [Download the film](https://github.com/dreafunnn/World-Fair-V2/releases/download/v1.0/World-Fair-V2.mp4) · [Complete project](https://github.com/dreafunnn/World-Fair-V2/releases/download/v1.0/World-Fair-V2.zip)

Start among the fairgoers, look up as the camera climbs the Tower of Jewels, and ride past a working model of the Panama Canal. The voice you hear at the canal comes from an Edison phonograph cylinder made for the attraction.

## Watching offline

Download the complete project from [Releases](https://github.com/dreafunnn/World-Fair-V2/releases/tag/v1.0) and unzip it. Open `src/archive/field-guide.html` in a browser to play any of twelve scenes alongside its sources. The master in `out/archive.mp4` includes chapters, selectable English captions and two audio tracks. The default track combines reconstructed ambience with the cylinder excerpt. The alternate track plays only the cylinder, with silence elsewhere.

The ZIP contains the five finished films, the imported archival excerpts and scans, generated media from the earlier reconstructions, source code, edit lists, captions and offline guides. The Git repository includes the project code, imported sources and a smaller web edition. Large production files are in the release ZIP. See [the previous four reconstructions](RECONSTRUCTIONS.md) for their methods and historical limitations.

## Inside the archival edition

| Time | Scene |
|---|---|
| 0:00 | Fairgoers passing the camera |
| 0:10.5 | Fountain of Energy and Tower of Jewels |
| 0:27.5 | Court of the Universe, with two separate basins |
| 0:31.5 | Court of the Ages and the Fountain of the Earth |
| 0:40.5 | The Panama Canal building and moving grandstand |
| 0:47 | The listening receivers and the Edison guide |
| 0:55 | A camera pan across the miniature waterway |
| 1:01.5 | Photographs of the Santa Fe Railway’s Grand Canyon attraction |
| 1:13.5 | Palace of Horticulture and the garden under the glass dome |
| 1:27.5 | Palace of Fine Arts, lagoon, colonnade and rotunda |
| 1:45.5 | Rooftops and San Francisco Bay |
| 1:54.5 | The Zone and the illuminated Tower of Jewels |

The 2 minute 10 second edit contains 101.5 seconds of moving film and 28.5 seconds of photographs. The tour combines separate recordings. Two scenes with a child performer come from *The Story of Jewel City*, filmed on the grounds. The Grand Canyon sequence uses photographs because footage of the ride could not be verified. The view of the garden moves up a single photograph. No new people, buildings or colors were generated for this edition.

## Sources and credits

- [The Bancroft Library, UC Berkeley](https://archive.org/details/cubanc_00001). Motion Picture 771 C, Exposition Players Company, 1915 footage preserved by California Revealed. Includes views of the visitors, the grounds, the staged scenes and the canal model.
- Prelinger Archives via Internet Archive. [Gould can 5390.1](https://archive.org/details/0633_Gould_can_5390_1_Panama-Pacific_International_Exposition_11_51_28_00) and [another surviving print](https://archive.org/details/PanamaPa1915_3). [The Phantom City](https://archive.org/details/0719_Phantom_City_A_Retrospect_of_the_Panama-Pacific_International_E_06_31_45_00), S. C. Long Productions, 1932, Frank Vail Collection, preserves the 1915 canal footage used at 0:44–0:55.
- [Library of Congress, Court of the Universe](https://www.loc.gov/pictures/item/2002706352/). Frank Morton Todd, *The Story of the Exposition*, [Court of Abundance](https://archive.org/details/storyofexpositio02todd/page/n452/mode/1up) and [under the Horticulture dome](https://archive.org/details/storyofexpositio04todd/page/n486/mode/1up).
- Official 1915 *Blue Book*, [Panama Canal](https://archive.org/download/bluebookcomprehe00pana/page/n311.jpg) and [Grand Canyon of Arizona](https://archive.org/download/bluebookcomprehe00pana/page/n315.jpg). [Santa Fe brochure](https://npshistory.com/publications/grca/brochures/ppie.pdf#page=4), [interior views collected by Wendy Waszut-Barrett](https://drypigment.net/2019/12/15/tales-from-a-scenic-artist-and-scholar-part-874-the-grand-canyon-exhibit-for-the-panama-pacific-international-exposition-and-walter-w-burridge/) and [Fred Harvey Collection, University of Arizona](https://lib.arizona.edu/special-collections/collections/fred-harvey-hotels-collection), AZ 326, box 11, folder 2, print 11-2-16.
- Harry Humphrey, *The Operation of the Panama Canal*, Zone D. Edison Blue Amberol cylinder excerpt courtesy of Rod Pickett via [Doug Boilesen’s Phonographia](https://phonographia.com/Fairs/1915%20PPIE.htm). The pairing of voice and images is editorial. The original silent film carried no ambient sound. The sound effects come from the earlier production.

Each collection supplies its own rights information. Public access to this project does not relicense third-party materials.

## Rebuilding

From the complete project directory run `bash scripts/archive/render.sh` with Python 3 and FFmpeg compiled with AAC and H.264 support. It uses the cached picture and builds both soundtracks, timed text, chapters and the final MP4 offline.

To remake the picture from the imported excerpts, use `bash scripts/archive/render.sh --picture` on macOS with Swift, AppKit, Python 3, NumPy, OpenCV and FFmpeg with libx264. The photographic edit uses only source frames. Work includes deinterlacing, frame registration, trimming damaged frames, light and contrast adjustments, crops, retiming and titles. The delivery format is 1440 × 1080 at 30 fps. The archive transfers contain less detail than the delivery resolution.

[Shot list](src/archive/shots.tsv) gives end times in the edit and in-points in the source reels, in seconds. For the Long reel, zero is 7:40 in the 1932 film. Photographs use pixel rectangles in x, y, width, height order. [Registration data](src/archive/registration.json) stores horizontal and vertical offsets and brightness corrections. Run `python3 scripts/archive/negative.py` to recalculate them.
