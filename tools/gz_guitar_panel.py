"""gz_guitar_panel.py - the pages Acousticz and Electricz share: playing, sequencing, strings, hands.

panel.py of each plugin calls play(), sequencers(), strings(), its own sound page(s), hands() and shown(), in that order.
Lists of names follow src/gz_player.h and gz_strings.h (tests/names.cpp compares them).
"""
from gz_contract import add, choice, col, page, ref, toggle, whole

NOTES = ["C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"]
TYPES = ["Maj", "min", "7", "Maj7", "m7", "sus2", "sus4", "add9", "m add9", "6", "9", "5", "dim", "aug", "m7b5", "7sus4"]
STRUMS = ["Campfire", "Quarters", "Eighths", "Down Up", "Folk Sixteen", "Ballad", "Boom Chick", "Boom Chicka", "Freight Train", "Backbeat",
          "Chop Pop", "Funk", "Scratch", "Disco", "Skank", "Offbeat", "Bossa", "Rumba", "Three Two", "Gallop", "Chug", "Slow Burn", "Stabs", "Flurry"]
PICKINGS = ["Travis", "Rise And Fall", "Wave", "Ballad", "Pinch Roll", "Roll", "Thumb Chord", "Bossa", "Lullaby", "Music Box", "Midnight",
            "Sparse", "Stairs", "Harp", "Tremolo", "Three Three 2"]
SONGS = ["I V vi IV", "vi IV I V", "I vi IV V", "I IV V IV", "Eight Bar Blues", "Canon", "ii V I", "Lo-Fi Loop", "Soul", "Rock", "Minor Loop",
         "Minor Blues", "Andalusia", "Sad Four", "Dorian", "Power", "Drift", "Suspended"]
STRINGS = ["Steel", "Bronze", "Silk", "Nylon", "Flatwound", "Nickel", "Gut", "Piano Wire"]
TUNINGS = ["Standard", "Half Down", "Drop D", "DADGAD", "Open G", "Open D", "Baritone", "Nashville", "Fifths", "Twins"]
VOICINGS = ["Open", "Barre", "High", "Power", "Small"]
PLAYS = ["Strum", "Pattern", "Picking", "Notes", "Lead"]
KEYS = ["Pads", "Scale", "Held"]
SCALES = ["Major", "Minor", "Dorian", "Mixolydian"]
RATES = ["1/8", "1/16", "1/8 T", "1/16 T"]
STEPS = ["Rest", "Down", "Up", "Chuck", "Bass", "Pinch"]
SONGMODE = ["Off", "On Held", "Auto"]
BARS = ["1/2 Bar", "1 Bar", "2 Bars", "4 Bars"]


def play(sound, more, volume=-6.0):
    """PLAY has the chords and the strings and no knob; its knobs are on KNOBS (press F1 again). more: two more columns for it."""
    page("PLAY")
    page("KNOBS")
    add("volume", "Volume", volume, -40.0, 6.0, "dB", dec=1, hidden=True)      # parameter 0: nudged by the MPC on every load
    col("HANDS")
    choice("play", "Play", PLAYS, 1)
    choice("strumpat", "Strumming", STRUMS, 0)
    choice("pickpat", "Picking", PICKINGS, 0)
    choice("song", "Song", SONGMODE, 0)
    col("SOUND")
    for id in sound:
        ref(id)
    for caption, ids in more:
        col(caption)
        for id in ids:
            ref(id)
    for k in range(1, 9):
        toggle("p%d" % k, "Chord Pad %d" % k)
    add("plate", "Strings Across", 0.5, 0, 1, "", dec=3, hidden=True)          # the touch strip over the drawn strings
    add("platex", "Strings Along", 0.6, 0, 1, "", dec=3, hidden=True)


def sequencers(chords):
    page("STRUM")
    col("STRUM")
    ref("strumpat")
    choice("srate", "Strum Rate", RATES, 1)
    whole("slen", "Strum Steps", 16, 1, 16)
    add("swing", "Swing", 0)
    page("PICK")
    col("PICK")
    ref("pickpat")
    choice("prate", "Pick Rate", RATES, 1)
    whole("plen", "Pick Steps", 16, 1, 16)
    add("thumb", "Thumb", 50)
    page("SONG")
    col("SONG")
    choice("prog", "Changes", SONGS, 0)
    ref("song")
    choice("bars", "Chord Length", BARS, 1)
    whole("songlen", "Song Steps", 4, 1, 8)
    for k in range(1, 17):
        choice("s%02d" % k, "Strum %d" % k, STEPS, 0, hidden=True)
    for k in range(1, 17):
        toggle("a%02d" % k, "Accent %d" % k)
    for string in range(6, 0, -1):
        for k in range(1, 17):
            toggle("n%d%02d" % (string, k), "String %d Step %d" % (string, k))
    for k in range(1, 9):
        choice("l%d" % k, "Song Step %d" % k, ["Chord %d" % c for c in range(1, 9)], k - 1 if k < 5 else k - 5, hidden=True)
    page("CHORDS")
    for a in (1, 3, 5, 7):
        col("CHORDS %d + %d" % (a, a + 1))
        for k in (a, a + 1):
            choice("c%dr" % k, "Chord %d" % k, NOTES, chords[k - 1][0])
            choice("c%dt" % k, "Chord %d Type" % k, TYPES, chords[k - 1][1])


def strings(set_, drone, twelve):
    page("STRINGS")
    col("STRINGS")
    choice("strings", "Strings", STRINGS, set_)
    add("sustain", "Sustain", 50)
    add("age", "String Age", 30)
    choice("twelve", "Courses", ["6 Strings", "12 Strings"], twelve)
    col("PICK")
    add("edge", "Pick Edge", 60)
    add("pickpos", "Pick Place", 40)
    add("scrape", "Pick Noise", 35)
    add("velo", "Velocity", 70)
    col("HANDS ON")
    add("palm", "Palm Mute", 0)
    add("squeak", "Finger Noise", 30)
    add("couple", "Sympathy", 35)
    add("tune", "Fine Tune", 0, -100, 100, "ct")
    col("WILD")
    add("buzz", "Buzz", 0)
    add("stiff", "Metal", 0)
    add("drone", drone, 0)
    add("bar", "Slide Bar", 0, -12, 12, "st", dec=1)


def hands():
    page("HAND")
    col("KEYS")
    choice("keys", "Keys", KEYS, 0)
    choice("key", "Key", NOTES, 7)
    choice("scale", "Scale", SCALES, 0)
    choice("hold", "Hold", ["Off", "On"], 0)
    col("FRETTING")
    choice("voicing", "Voicing", VOICINGS, 0)
    whole("position", "Position", 0, 0, 12)
    choice("tuning", "Tuning", TUNINGS, 0)
    whole("capo", "Capo", 0, 0, 12)
    col("STROKE")
    add("speed", "Strum Speed", 40)
    add("human", "Human", 25)
    add("upstroke", "Up Strokes", 60)
    add("release", "Release", 30)
    col("BEND")
    whole("bend", "Bend Range", 2, 1, 24, "st")
    add("vib", "Vibrato", 0)
    add("vrate", "Vibrato Rate", 5.2, 0.5, 12, "Hz", "log", dec=1)
    ref("volume")


VIB, DOT = 12, 7           # frames of a drawn string's swing; a dot's places: none, open, five frets


def shown():
    """The pictures the engine drives. Returns the first index."""
    from gz_contract import params
    first = len(params)
    for k in range(6):
        whole("v%d" % (6 - k), "Swing %d" % (6 - k), 0, 0, VIB - 1, hidden=True)
    for k in range(6):
        whole("d%d" % (6 - k), "Finger %d" % (6 - k), 0, 0, DOT - 1, hidden=True)
    whole("neck", "Neck Place", 0, 0, 15, hidden=True)
    whole("stepnow", "Step Now", 0, 0, 16, hidden=True)
    whole("songnow", "Song Now", 0, 0, 8, hidden=True)
    return first


def keyboard(first="Pads"):
    """The KEYS buttons in the header of PLAY, on no knob: what a key is, and the chord on every key. Call it last: it stands behind the pictures."""
    choice("keymode", "Keyboard", [first, "Chord", "Strings", "Notes"], 0, hidden=True)
    choice("keychord", "Key Chord", ["In Key"] + TYPES, 1, hidden=True)
