"""Acousticz's factory programs. python tools/bank.py [--level | --check]   (see gz_guitar_bank.py)"""
import panel
from gz_guitar_bank import P, main

PROGRAMS = [
    # ---- strummed
    P("Campfire", play="Pattern", strumpat="Campfire", key="G"),
    P("Big Jumbo", play="Pattern", strumpat="Folk Sixteen", body="Jumbo", key="D", room=26, rsize=55, edge=66),
    P("Twelve In The Sun", play="Pattern", strumpat="Down Up", body="Jumbo", twelve="12 Strings", age=12, prog="I vi IV V", key="D", capo=2, room=24),
    P("Touch The Strings", play="Strum", body="Dreadnought", strumpat="Quarters", couple=50, room=30, key="G"),
    P("Slow Ballad", play="Pattern", strumpat="Ballad", body="Parlor", strings="Silk", prog="Sad Four", key="A", speed=22, room=34, rsize=60, edge=35),
    P("Freight Train", play="Pattern", strumpat="Freight Train", body="Dreadnought", strings="Steel", prog="I IV V IV", key="E", edge=78, scrape=50),
    P("Boom Chick", play="Pattern", strumpat="Boom Chicka", body="Archtop", prog="I IV V IV", key="C", palm=14, swing=20, room=12),
    P("Bedroom Take", play="Pattern", strumpat="Backbeat", body="Parlor", mic=62, age=60, human=45, squeak=50, room=8, prog="Lo-Fi Loop", key="A"),
    P("Drop D Drive", play="Pattern", strumpat="Gallop", tuning="Drop D", voicing="Power", prog="Power", key="D", strings="Steel", edge=80, palm=20),
    P("Coast Road", play="Pattern", strumpat="Folk Sixteen", tuning="DADGAD", prog="Suspended", key="D", twelve="12 Strings", couple=60, room=30),
    P("Percussive Folk", play="Pattern", strumpat="Chop Pop", body="Dreadnought", prog="vi IV I V", key="C", scrape=60, speed=60, thumb=70),
    P("Offbeat Uke", play="Pattern", strumpat="Offbeat", body="Ukulele", strings="Nylon", voicing="Small", tuning="Nashville", key="C", room=15, edge=40),
    P("Song On Its Own", play="Pattern", strumpat="Campfire", song="Auto", prog="Canon", songlen=8, bars="1/2 Bar", key="D", room=26),
    # ---- picked
    P("Travis Thumb", play="Picking", pickpat="Travis", body="Dreadnought", prog="I vi IV V", key="C", thumb=70, edge=45),
    P("Nylon Lullaby", play="Picking", pickpat="Lullaby", body="Classical", strings="Nylon", edge=22, pickpos=52, key="C", prog="Canon", room=36, rsize=62, scrape=15),
    P("Bossa Night", play="Picking", pickpat="Bossa", body="Classical", strings="Nylon", prog="ii V I", key="F", edge=25, room=16, swing=12, scrape=18),
    P("Gut Strings", play="Picking", pickpat="Rise And Fall", body="Parlor", strings="Gut", key="E", prog="Minor Loop", edge=28, room=24, sustain=35),
    P("Midnight Harp", play="Picking", pickpat="Harp", twelve="12 Strings", body="Jumbo", key="A", prog="Drift", couple=80, room=52, rsize=80, sustain=70),
    P("Banjo Roll", play="Picking", pickpat="Roll", body="Banjo", strings="Steel", tuning="Open G", key="G", prog="I IV V IV", edge=82, sustain=35, room=10),
    P("Porch Slide", play="Picking", pickpat="Sparse", body="Resonator", tuning="Open D", key="D", prog="Eight Bar Blues", bar=0.15, edge=70, buzz=8, vib=18),
    P("Music Box", play="Picking", pickpat="Music Box", body="Ukulele", capo=12, strings="Nylon", key="C", edge=50, sustain=62, room=40, couple=55),
    P("Andalusian Dust", play="Picking", pickpat="Tremolo", body="Classical", strings="Nylon", prog="Andalusia", key="A", edge=44, speed=70, room=28, scrape=30),
    P("Tin Roof Rain", play="Picking", pickpat="Three Three 2", body="Resonator", key="E", prog="Dorian", edge=60, room=30, prate="1/16"),
    P("Tape Of A Guitar", play="Picking", pickpat="Midnight", body="Parlor", mic=80, age=78, tune=-14, vib=10, vrate=0.8, high=-5, key="A", prog="Lo-Fi Loop"),
    # ---- played from keys
    P("Clean Dreadnought", play="Notes", body="Dreadnought", hold="Off", room=16),
    P("Concert Nylon", play="Notes", body="Classical", strings="Nylon", edge=24, room=30, rsize=62, scrape=14),
    P("Archtop Notes", play="Notes", body="Archtop", strings="Flatwound", edge=36, room=12, low=2),
    P("Felt And Wire", width=60, play="Notes", body="Archtop", strings="Piano Wire", edge=12, pickpos=80, sustain=85, couple=70, room=34, rsize=70),
    P("Lead Steel", play="Lead", body="Dreadnought", strings="Steel", vib=24, edge=70, room=22, bend=2),
    P("Bowed Cabin", play="Lead", body="Barn Door", drone=78, sustain=90, edge=20, vib=22, room=46, rsize=70, release=60),
    # ---- the odd ones
    P("Cigar Box Stomp", play="Pattern", strumpat="Gallop", body="Cigar Box", tuning="Open G", voicing="Power", prog="Power", key="G", buzz=30, edge=85, age=55),
    P("Glass Guitar", play="Picking", pickpat="Wave", body="Glass", strings="Piano Wire", edge=45, sustain=82, couple=85, room=48, rsize=75, key="E", prog="Drift", ring=72),
    P("Oil Drum Blues", play="Picking", pickpat="Thumb Chord", body="Oil Drum", tuning="Open D", prog="Minor Blues", key="E", ring=70, buzz=18, age=40),
    P("Barn Dance", play="Pattern", strumpat="Boom Chicka", body="Barn Door", prog="I IV V IV", key="A", twelve="12 Strings", ring=60, scrape=60),
    P("Kettle Boil", play="Picking", pickpat="Stairs", body="Tea Kettle", ring=85, amount=100, key="C", prog="Suspended", stiff=22, room=30),
    P("Icebox", play="Pattern", strumpat="Slow Burn", body="Icebox", strings="Steel", ring=80, amount=100, prog="Sad Four", key="E", room=56, rsize=88, rtone=70),
    P("Prepared Strings", play="Picking", pickpat="Stairs", stiff=68, buzz=40, body="Parlor", strings="Piano Wire", key="D", prog="Dorian", sustain=62),
    P("Bow The Barn", play="Strum", drone=88, body="Barn Door", sustain=95, speed=10, couple=80, room=60, rsize=90, edge=15, key="D", tuning="Open D"),
    P("Baritone Fog", play="Picking", pickpat="Sparse", tuning="Baritone", body="Jumbo", strings="Bronze", low=4, high=-2, room=54, rsize=92, sustain=88, key="B", prog="Drift"),
    P("Dead Thumbs", play="Picking", pickpat="Three Three 2", palm=70, body="Cigar Box", edge=62, scrape=70, key="A", prog="Minor Loop", couple=0, room=8),
]

if __name__ == "__main__":
    main(panel.root, PROGRAMS, "volume")
