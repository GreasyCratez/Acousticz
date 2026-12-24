// Written by tools/bank.py: do not edit.
#pragma once
#include "gp_params.h"
namespace gp {
struct BankValue { int id; float value; };
struct BankProgram { const char* name; int count; BankValue values[13]; };
static const BankProgram factoryBank[] = {
    {"Campfire", 4, {{kplay, 1}, {kstrumpat, 0}, {kkey, 7}, {kvolume, -7}}},
    {"Big Jumbo", 8, {{kplay, 1}, {kstrumpat, 4}, {kbody, 1}, {kkey, 2}, {kroom, 26}, {krsize, 55}, {kedge, 66}, {kvolume, -3.6f}}},
    {"Twelve In The Sun", 10, {{kplay, 1}, {kstrumpat, 3}, {kbody, 1}, {ktwelve, 1}, {kage, 12}, {kprog, 2}, {kkey, 2}, {kcapo, 2}, {kroom, 24}, {kvolume, -7.4f}}},
    {"Touch The Strings", 7, {{kplay, 0}, {kbody, 0}, {kstrumpat, 1}, {kcouple, 50}, {kroom, 30}, {kkey, 7}, {kvolume, -6.9f}}},
    {"Slow Ballad", 11, {{kplay, 1}, {kstrumpat, 5}, {kbody, 2}, {kstrings, 2}, {kprog, 13}, {kkey, 9}, {kspeed, 22}, {kroom, 34}, {krsize, 60}, {kedge, 35}, {kvolume, -5.6f}}},
    {"Freight Train", 9, {{kplay, 1}, {kstrumpat, 8}, {kbody, 0}, {kstrings, 0}, {kprog, 3}, {kkey, 4}, {kedge, 78}, {kscrape, 50}, {kvolume, -2}}},
    {"Boom Chick", 9, {{kplay, 1}, {kstrumpat, 7}, {kbody, 4}, {kprog, 3}, {kkey, 0}, {kpalm, 14}, {kswing, 20}, {kroom, 12}, {kvolume, -8.3f}}},
    {"Bedroom Take", 11, {{kplay, 1}, {kstrumpat, 9}, {kbody, 2}, {kmic, 62}, {kage, 60}, {khuman, 45}, {ksqueak, 50}, {kroom, 8}, {kprog, 7}, {kkey, 9}, {kvolume, -4.1f}}},
    {"Drop D Drive", 10, {{kplay, 1}, {kstrumpat, 19}, {ktuning, 2}, {kvoicing, 3}, {kprog, 15}, {kkey, 2}, {kstrings, 0}, {kedge, 80}, {kpalm, 20}, {kvolume, -4.4f}}},
    {"Coast Road", 9, {{kplay, 1}, {kstrumpat, 4}, {ktuning, 3}, {kprog, 17}, {kkey, 2}, {ktwelve, 1}, {kcouple, 60}, {kroom, 30}, {kvolume, -11.7f}}},
    {"Percussive Folk", 9, {{kplay, 1}, {kstrumpat, 10}, {kbody, 0}, {kprog, 1}, {kkey, 0}, {kscrape, 60}, {kspeed, 60}, {kthumb, 70}, {kvolume, -5.6f}}},
    {"Offbeat Uke", 10, {{kplay, 1}, {kstrumpat, 15}, {kbody, 8}, {kstrings, 3}, {kvoicing, 4}, {ktuning, 7}, {kkey, 0}, {kroom, 15}, {kedge, 40}, {kvolume, -1.2f}}},
    {"Song On Its Own", 9, {{kplay, 1}, {kstrumpat, 0}, {ksong, 2}, {kprog, 5}, {ksonglen, 8}, {kbars, 0}, {kkey, 2}, {kroom, 26}, {kvolume, -6}}},
    {"Travis Thumb", 8, {{kplay, 2}, {kpickpat, 0}, {kbody, 0}, {kprog, 2}, {kkey, 0}, {kthumb, 70}, {kedge, 45}, {kvolume, -2}}},
    {"Nylon Lullaby", 12, {{kplay, 2}, {kpickpat, 8}, {kbody, 3}, {kstrings, 3}, {kedge, 22}, {kpickpos, 52}, {kkey, 0}, {kprog, 5}, {kroom, 36}, {krsize, 62}, {kscrape, 15}, {kvolume, 0.4f}}},
    {"Bossa Night", 11, {{kplay, 2}, {kpickpat, 7}, {kbody, 3}, {kstrings, 3}, {kprog, 6}, {kkey, 5}, {kedge, 25}, {kroom, 16}, {kswing, 12}, {kscrape, 18}, {kvolume, -0.5f}}},
    {"Gut Strings", 10, {{kplay, 2}, {kpickpat, 1}, {kbody, 2}, {kstrings, 6}, {kkey, 4}, {kprog, 10}, {kedge, 28}, {kroom, 24}, {ksustain, 35}, {kvolume, 2.4f}}},
    {"Midnight Harp", 11, {{kplay, 2}, {kpickpat, 13}, {ktwelve, 1}, {kbody, 1}, {kkey, 9}, {kprog, 16}, {kcouple, 80}, {kroom, 52}, {krsize, 80}, {ksustain, 70}, {kvolume, -0.4f}}},
    {"Banjo Roll", 11, {{kplay, 2}, {kpickpat, 5}, {kbody, 6}, {kstrings, 0}, {ktuning, 4}, {kkey, 7}, {kprog, 3}, {kedge, 82}, {ksustain, 35}, {kroom, 10}, {kvolume, -4}}},
    {"Porch Slide", 11, {{kplay, 2}, {kpickpat, 11}, {kbody, 5}, {ktuning, 5}, {kkey, 2}, {kprog, 4}, {kbar, 0.15f}, {kedge, 70}, {kbuzz, 8}, {kvib, 18}, {kvolume, 0.8f}}},
    {"Music Box", 11, {{kplay, 2}, {kpickpat, 9}, {kbody, 8}, {kcapo, 12}, {kstrings, 3}, {kkey, 0}, {kedge, 50}, {ksustain, 62}, {kroom, 40}, {kcouple, 55}, {kvolume, 4.4f}}},
    {"Andalusian Dust", 11, {{kplay, 2}, {kpickpat, 14}, {kbody, 3}, {kstrings, 3}, {kprog, 12}, {kkey, 9}, {kedge, 44}, {kspeed, 70}, {kroom, 28}, {kscrape, 30}, {kvolume, 1.1f}}},
    {"Tin Roof Rain", 9, {{kplay, 2}, {kpickpat, 15}, {kbody, 5}, {kkey, 4}, {kprog, 14}, {kedge, 60}, {kroom, 30}, {kprate, 1}, {kvolume, -1.5f}}},
    {"Tape Of A Guitar", 12, {{kplay, 2}, {kpickpat, 10}, {kbody, 2}, {kmic, 80}, {kage, 78}, {ktune, -14}, {kvib, 10}, {kvrate, 0.8f}, {khigh, -5}, {kkey, 9}, {kprog, 7}, {kvolume, -0.1f}}},
    {"Clean Dreadnought", 5, {{kplay, 3}, {kbody, 0}, {khold, 0}, {kroom, 16}, {kvolume, -2}}},
    {"Concert Nylon", 8, {{kplay, 3}, {kbody, 3}, {kstrings, 3}, {kedge, 24}, {kroom, 30}, {krsize, 62}, {kscrape, 14}, {kvolume, -5}}},
    {"Archtop Notes", 7, {{kplay, 3}, {kbody, 4}, {kstrings, 4}, {kedge, 36}, {kroom, 12}, {klow, 2}, {kvolume, -4.6f}}},
    {"Felt And Wire", 11, {{kwidth, 60}, {kplay, 3}, {kbody, 4}, {kstrings, 7}, {kedge, 12}, {kpickpos, 80}, {ksustain, 85}, {kcouple, 70}, {kroom, 34}, {krsize, 70}, {kvolume, -2.8f}}},
    {"Lead Steel", 8, {{kplay, 4}, {kbody, 0}, {kstrings, 0}, {kvib, 24}, {kedge, 70}, {kroom, 22}, {kbend, 2}, {kvolume, 3.4f}}},
    {"Bowed Cabin", 10, {{kplay, 4}, {kbody, 11}, {kdrone, 78}, {ksustain, 90}, {kedge, 20}, {kvib, 22}, {kroom, 46}, {krsize, 70}, {krelease, 60}, {kvolume, 1.1f}}},
    {"Cigar Box Stomp", 11, {{kplay, 1}, {kstrumpat, 19}, {kbody, 7}, {ktuning, 4}, {kvoicing, 3}, {kprog, 15}, {kkey, 7}, {kbuzz, 30}, {kedge, 85}, {kage, 55}, {kvolume, -4.3f}}},
    {"Glass Guitar", 13, {{kplay, 2}, {kpickpat, 2}, {kbody, 9}, {kstrings, 7}, {kedge, 45}, {ksustain, 82}, {kcouple, 85}, {kroom, 48}, {krsize, 75}, {kkey, 4}, {kprog, 16}, {kring, 72}, {kvolume, -3.2f}}},
    {"Oil Drum Blues", 10, {{kplay, 2}, {kpickpat, 6}, {kbody, 10}, {ktuning, 5}, {kprog, 11}, {kkey, 4}, {kring, 70}, {kbuzz, 18}, {kage, 40}, {kvolume, 2.8f}}},
    {"Barn Dance", 9, {{kplay, 1}, {kstrumpat, 7}, {kbody, 11}, {kprog, 3}, {kkey, 9}, {ktwelve, 1}, {kring, 60}, {kscrape, 60}, {kvolume, -6.7f}}},
    {"Kettle Boil", 10, {{kplay, 2}, {kpickpat, 12}, {kbody, 12}, {kring, 85}, {kamount, 100}, {kkey, 0}, {kprog, 17}, {kstiff, 22}, {kroom, 30}, {kvolume, -2.8f}}},
    {"Icebox", 12, {{kplay, 1}, {kstrumpat, 21}, {kbody, 13}, {kstrings, 0}, {kring, 80}, {kamount, 100}, {kprog, 13}, {kkey, 4}, {kroom, 56}, {krsize, 88}, {krtone, 70}, {kvolume, -5.4f}}},
    {"Prepared Strings", 10, {{kplay, 2}, {kpickpat, 12}, {kstiff, 68}, {kbuzz, 40}, {kbody, 2}, {kstrings, 7}, {kkey, 2}, {kprog, 14}, {ksustain, 62}, {kvolume, -4.9f}}},
    {"Bow The Barn", 12, {{kplay, 0}, {kdrone, 88}, {kbody, 11}, {ksustain, 95}, {kspeed, 10}, {kcouple, 80}, {kroom, 60}, {krsize, 90}, {kedge, 15}, {kkey, 2}, {ktuning, 5}, {kvolume, -3.8f}}},
    {"Baritone Fog", 13, {{kplay, 2}, {kpickpat, 11}, {ktuning, 6}, {kbody, 1}, {kstrings, 1}, {klow, 4}, {khigh, -2}, {kroom, 54}, {krsize, 92}, {ksustain, 88}, {kkey, 11}, {kprog, 16}, {kvolume, -3.8f}}},
    {"Dead Thumbs", 11, {{kplay, 2}, {kpickpat, 15}, {kpalm, 70}, {kbody, 7}, {kedge, 62}, {kscrape, 70}, {kkey, 9}, {kprog, 10}, {kcouple, 0}, {kroom, 8}, {kvolume, -1}}},
};
}
