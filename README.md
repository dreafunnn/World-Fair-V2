# World Fair V2

**San Francisco, 1915 · A Magic Carpet Ride**

[Watch Promenade](https://dreafunnn.github.io/World-Fair-V2/) · [Download the original promenade.mp4](https://github.com/dreafunnn/World-Fair-V2/releases/download/v1.0/promenade.mp4) · [Illustrated guide](https://dreafunnn.github.io/World-Fair-V2/guide.html) · [Complete project](https://github.com/dreafunnn/World-Fair-V2/releases/download/v1.0/World-Fair-V2.zip)

[![The Tower of Jewels from the South Gardens in Promenade](docs/promenade.jpg)](https://dreafunnn.github.io/World-Fair-V2/)

The featured film, **`promenade.mp4`**, is an 83-second digital reconstruction of the Panama-Pacific International Exposition. Travel from the South Gardens to the Panama Canal model, ride through a painted Grand Canyon and cross the Palace of Fine Arts lagoon before the searchlights come on.

The film combines computer animation and AI-generated footage. The illustrated guide pairs eleven views with the photographs and illustrations that inspired them. The reconstructed visitor scenes, colors and camera path are artistic interpretations. At the canal you can hear an excerpt from the original Edison audio guide.

[Explore the route and production notes](RECONSTRUCTIONS.md) · [Watch the separate archival edition](https://dreafunnn.github.io/World-Fair-V2/archive.html)

## Watching offline

The [full project ZIP](https://github.com/dreafunnn/World-Fair-V2/releases/download/v1.0/World-Fair-V2.zip) contains all five films, the source media used in the edits, captions, code and offline guides.

- Open **`out/promenade.mp4`** for the featured film in 1080p at 60 fps. Select the English *Landmarks* track for captions. Its guide is `src/promenade/field-guide.html`.
- Open `out/archive.mp4` for the 2 minute 10 second film made from archival footage and photographs. Its guide is `src/archive/field-guide.html`.

The repository contains web copies of both films under `docs/`. The larger production files are in the complete ZIP on [GitHub Releases](https://github.com/dreafunnn/World-Fair-V2/releases/tag/v1.0).

## Rebuilding Promenade

From the unzipped project, run `bash scripts/promenade/render.sh` on macOS with the Command Line Tools, FFmpeg with libx264 and Python 3.12 or newer. See the [production notes](RECONSTRUCTIONS.md#rebuild) for the scene files and render options.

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

## Archival edition sources and credits

- [The Bancroft Library, UC Berkeley](https://archive.org/details/cubanc_00001). Motion Picture 771 C, Exposition Players Company, 1915 footage preserved by California Revealed. Includes views of the visitors, the grounds, the staged scenes and the canal model.
- Prelinger Archives via Internet Archive. [Gould can 5390.1](https://archive.org/details/0633_Gould_can_5390_1_Panama-Pacific_International_Exposition_11_51_28_00) and [another surviving print](https://archive.org/details/PanamaPa1915_3). [The Phantom City](https://archive.org/details/0719_Phantom_City_A_Retrospect_of_the_Panama-Pacific_International_E_06_31_45_00), S. C. Long Productions, 1932, Frank Vail Collection, preserves the 1915 canal footage used at 0:44–0:55.
- [Library of Congress, Court of the Universe](https://www.loc.gov/pictures/item/2002706352/). Frank Morton Todd, *The Story of the Exposition*, [Court of Abundance](https://archive.org/details/storyofexpositio02todd/page/n452/mode/1up) and [under the Horticulture dome](https://archive.org/details/storyofexpositio04todd/page/n486/mode/1up).
- Official 1915 *Blue Book*, [Panama Canal](https://archive.org/download/bluebookcomprehe00pana/page/n311.jpg) and [Grand Canyon of Arizona](https://archive.org/download/bluebookcomprehe00pana/page/n315.jpg). [Santa Fe brochure](https://npshistory.com/publications/grca/brochures/ppie.pdf#page=4), [interior views collected by Wendy Waszut-Barrett](https://drypigment.net/2019/12/15/tales-from-a-scenic-artist-and-scholar-part-874-the-grand-canyon-exhibit-for-the-panama-pacific-international-exposition-and-walter-w-burridge/) and [Fred Harvey Collection, University of Arizona](https://lib.arizona.edu/special-collections/collections/fred-harvey-hotels-collection), AZ 326, box 11, folder 2, print 11-2-16.
- Harry Humphrey, *The Operation of the Panama Canal*, Zone D. Edison Blue Amberol cylinder excerpt courtesy of Rod Pickett via [Doug Boilesen’s Phonographia](https://phonographia.com/Fairs/1915%20PPIE.htm). The pairing of voice and images is editorial. The original silent film carried no ambient sound. The sound effects come from the earlier production.

Each collection supplies its own rights information. Public access to this project does not relicense third-party materials.

## Rebuilding the archival edition

From the complete project directory run `bash scripts/archive/render.sh` with Python 3 and FFmpeg compiled with AAC and H.264 support. It uses the cached picture and builds both soundtracks, timed text, chapters and the final MP4 offline.

To remake the picture from the imported excerpts, use `bash scripts/archive/render.sh --picture` on macOS with Swift, AppKit, Python 3, NumPy, OpenCV and FFmpeg with libx264. The photographic edit uses only source frames. Work includes deinterlacing, frame registration, trimming damaged frames, light and contrast adjustments, crops, retiming and titles. The delivery format is 1440 × 1080 at 30 fps. The archive transfers contain less detail than the delivery resolution.

[Shot list](src/archive/shots.tsv) gives end times in the edit and in-points in the source reels, in seconds. For the Long reel, zero is 7:40 in the 1932 film. Photographs use pixel rectangles in x, y, width, height order. [Registration data](src/archive/registration.json) stores horizontal and vertical offsets and brightness corrections. Run `python3 scripts/archive/negative.py` to recalculate them.
