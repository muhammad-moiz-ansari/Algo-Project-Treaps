#pragma once
#include <vector>
#include <string>
#include "Timer.h"
#include "Post.h"
#include "BST.h"
#include "Treap.h"


// 1. ORIGINAL SMALL DATASET (Normalized IDs)
const std::vector<Post> TEST_DATASET = {
    Post("post001", 1554076800, 55), Post("post002", 1554076800, 12), Post("post003", 1554076800, 27),
    Post("post004", 1554076800, 14), Post("post005", 1554076800, -2), Post("post006", 1554076800, 22),
    Post("post007", 1554076800, 1), Post("post008", 1554076800, 4), Post("post009", 1554076800, 3),
    Post("post010", 1554076800, 7), Post("post011", 1554076800, 5), Post("post012", 1554076800, 1),
    Post("post013", 1554076800, 1), Post("post014", 1554076800, 1), Post("post015", 1554076800, 4),
    Post("post016", 1554076800, 7), Post("post017", 1554076800, 1), Post("post018", 1554076800, 2),
    Post("post019", 1554076800, -1), Post("post020", 1554076800, 5), Post("post021", 1554076800, 0),
    Post("post022", 1554076800, 1), Post("post023", 1554076800, 3), Post("post024", 1554076800, 1),
    Post("post025", 1554076800, 1), Post("post026", 1554076800, 3), Post("post027", 1554076800, 5),
    Post("post028", 1554076800, 2), Post("post029", 1554076800, 1), Post("post030", 1554076800, 582),
    Post("post031", 1554076800, 1), Post("post032", 1554076800, 2), Post("post033", 1554076800, -7),
    Post("post034", 1554076800, 2), Post("post035", 1554076800, 5), Post("post036", 1554076800, 1),
    Post("post037", 1554076800, 4), Post("post038", 1554076800, 1), Post("post039", 1554076800, 2),
    Post("post040", 1554076800, 1), Post("post041", 1554076800, 1), Post("post042", 1554076800, 3),
    Post("post043", 1554076800, 0), Post("post044", 1554076800, 1), Post("post045", 1554076800, 1),
    Post("post046", 1554076800, 1), Post("post047", 1554076800, 78), Post("post048", 1554076800, 2),
    Post("post049", 1554076800, 29), Post("post050", 1554076800, 22), Post("post051", 1554076800, 3),
    Post("post052", 1554076800, 1), Post("post053", 1554076800, 5), Post("post054", 1554076800, 6),
    Post("post055", 1554076800, 3), Post("post056", 1554076801, 1), Post("post057", 1554076801, 6),
    Post("post058", 1554076801, 2), Post("post059", 1554076801, 1), Post("post060", 1554076801, 1),
    Post("post061", 1554076801, 1), Post("post062", 1554076801, 1), Post("post063", 1554076801, -1),
    Post("post064", 1554076801, 2), Post("post065", 1554076801, 42), Post("post066", 1554076801, 2),
    Post("post067", 1554076801, 5), Post("post068", 1554076801, 2), Post("post069", 1554076801, 1),
    Post("post070", 1554076801, 2), Post("post071", 1554076801, -9), Post("post072", 1554076801, -2),
    Post("post073", 1554076801, 4), Post("post074", 1554076801, 1), Post("post075", 1554076801, -7),
    Post("post076", 1554076801, 52), Post("post077", 1554076801, 1), Post("post078", 1554076801, -5),
    Post("post079", 1554076801, 1), Post("post080", 1554076801, 6), Post("post081", 1554076801, 0),
    Post("post082", 1554076801, 1), Post("post083", 1554076801, 2), Post("post084", 1554076801, 50),
    Post("post085", 1554076801, 14), Post("post086", 1554076801, 1), Post("post087", 1554076801, 1),
    Post("post088", 1554076801, 1), Post("post089", 1554076801, 23), Post("post090", 1554076801, 1),
    Post("post091", 1554076801, 1), Post("post092", 1554076801, 2), Post("post093", 1554076801, 1),
    Post("post094", 1554076801, 2), Post("post095", 1554076801, 1), Post("post096", 1554076801, 1),
    Post("post097", 1554076801, 1), Post("post098", 1554076801, 8), Post("post099", 1554076801, 1),
    Post("post100", 1554076801, 5)
};

// 2. NEW LARGE DATASET (Raw Data from User)
const std::vector<Post> TEST_DATASET_LARGE = {
    Post("ejuwdv3", 1554098045, 1), Post("ejuwdv4", 1554098045, -2), Post("ejuwdv5", 1554098045, 1),
    Post("ejuwdv6", 1554098045, 7), Post("ejuwdv7", 1554098045, 1), Post("ejuwdv8", 1554098045, 3),
    Post("ejuwdv9", 1554098045, 2), Post("ejuwdva", 1554098045, 1), Post("ejuwdvb", 1554098045, 1),
    Post("ejuwdvc", 1554098045, 3), Post("ejuwdvd", 1554098045, 1), Post("ejuwdve", 1554098045, 1),
    Post("ejuwdvf", 1554098045, 2), Post("ejuwdvg", 1554098045, 3), Post("ejuwdvh", 1554098045, 1),
    Post("ejuwdvi", 1554098046, 1), Post("ejuwdvj", 1554098046, 1), Post("ejuwdvk", 1554098046, 1),
    Post("ejuwdvl", 1554098046, 1), Post("ejuwdvm", 1554098046, 1), Post("ejuwdvn", 1554098046, 1),
    Post("ejuwdvo", 1554098046, 2), Post("ejuwdvp", 1554098046, 1), Post("ejuwdvq", 1554098046, 11),
    Post("ejuwdvr", 1554098046, 1), Post("ejuwdvs", 1554098046, 1), Post("ejuwdvt", 1554098046, 9),
    Post("ejuwdvu", 1554098046, 3), Post("ejuwdvv", 1554098046, 1), Post("ejuwdvw", 1554098046, -5),
    Post("ejuwdvx", 1554098046, 1), Post("ejuwdvy", 1554098046, 1), Post("ejuwdvz", 1554098046, 1),
    Post("ejuwdw0", 1554098046, 2), Post("ejuwdw1", 1554098046, 3), Post("ejuwdw2", 1554098046, 2),
    Post("ejuwdw4", 1554098046, 0), Post("ejuwdw5", 1554098046, 8), Post("ejuwdw6", 1554098046, 3),
    Post("ejuwdw7", 1554098046, 6), Post("ejuwdw8", 1554098046, 7), Post("ejuwdw9", 1554098046, 9),
    Post("ejuwdwa", 1554098046, 5), Post("ejuwdwb", 1554098046, 1), Post("ejuwdwc", 1554098046, 2),
    Post("ejuwdwd", 1554098046, 2), Post("ejuwdwe", 1554098047, -3), Post("ejuwdwf", 1554098047, 1),
    Post("ejuwdwg", 1554098047, 7), Post("ejuwdwh", 1554098047, 1), Post("ejuwdwi", 1554098047, -2),
    Post("ejuwdwj", 1554098047, 3), Post("ejuwdwk", 1554098047, 1), Post("ejuwdwl", 1554098047, 1),
    Post("ejuwdwm", 1554098047, 1), Post("ejuwdwn", 1554098047, 1), Post("ejuwdwo", 1554098047, 3),
    Post("ejuwdwp", 1554098047, 1), Post("ejuwdwq", 1554098047, 1), Post("ejuwdwr", 1554098047, 2),
    Post("ejuwdws", 1554098047, 2), Post("ejuwdwt", 1554098047, 2), Post("ejuwdwu", 1554098047, 1),
    Post("ejuwdwv", 1554098047, 0), Post("ejuwdww", 1554098047, 1), Post("ejuwdwx", 1554098047, 10),
    Post("ejuwdwy", 1554098047, 2), Post("ejuwdwz", 1554098047, 3), Post("ejuwdx0", 1554098047, 7),
    Post("ejuwdx1", 1554098047, 2), Post("ejuwdx2", 1554098047, 1), Post("ejuwdx3", 1554098047, 2),
    Post("ejuwdx4", 1554098047, 1), Post("ejuwdx6", 1554098047, -1), Post("ejuwdx7", 1554098047, 1),
    Post("ejuwdx8", 1554098047, -16), Post("ejuwdx9", 1554098047, 4), Post("ejuwdxa", 1554098048, 2),
    Post("ejuwdxb", 1554098048, 1), Post("ejuwdxc", 1554098048, 1), Post("ejuwdxd", 1554098048, 5),
    Post("ejuwdxe", 1554098048, 3), Post("ejuwdxf", 1554098048, 5), Post("ejuwdxg", 1554098048, 1),
    Post("ejuwdxh", 1554098048, 23), Post("ejuwdxi", 1554098048, 2), Post("ejuwdxj", 1554098048, 155),
    Post("ejuwdxk", 1554098048, 5), Post("ejuwdxl", 1554098048, 1), Post("ejuwdxm", 1554098048, 0),
    Post("ejuwdxn", 1554098048, 10), Post("ejuwdxo", 1554098048, 1), Post("ejuwdxp", 1554098048, 1),
    Post("ejuwdxq", 1554098048, 36), Post("ejuwdxr", 1554098048, 3), Post("ejuwdxs", 1554098048, 2),
    Post("ejuwdxt", 1554098048, 1), Post("ejuwdxu", 1554098048, 2), Post("ejuwdxv", 1554098048, 3),
    Post("ejuwdxw", 1554098048, 2), Post("ejuwdxx", 1554098048, 8), Post("ejuwdxy", 1554098048, 1),
    Post("ejuwdxz", 1554098048, 1), Post("ejuwdy0", 1554098048, 1), Post("ejuwdy1", 1554098048, 1),
    Post("ejuwdy2", 1554098048, 3), Post("ejuwdy3", 1554098048, 2), Post("ejuwdy4", 1554098049, 16),
    Post("ejuwdy5", 1554098049, 1), Post("ejuwdy6", 1554098049, 1), Post("ejuwdy7", 1554098049, 1),
    Post("ejuwdy8", 1554098049, -5), Post("ejuwdy9", 1554098049, 1), Post("ejuwdya", 1554098049, 1),
    Post("ejuwdyb", 1554098049, 2), Post("ejuwdyc", 1554098049, 1), Post("ejuwdyd", 1554098049, 5),
    Post("ejuwdye", 1554098049, 13), Post("ejuwdyf", 1554098049, 1), Post("ejuwdyg", 1554098049, 2),
    Post("ejuwdyh", 1554098049, 1), Post("ejuwdyi", 1554098049, 3), Post("ejuwdyj", 1554098049, 3),
    Post("ejuwdyk", 1554098049, 1), Post("ejuwdyl", 1554098049, 2), Post("ejuwdym", 1554098049, 1),
    Post("ejuwdyn", 1554098049, 3), Post("ejuwdyo", 1554098049, -1), Post("ejuwdyp", 1554098049, 3),
    Post("ejuwdyq", 1554098049, 1), Post("ejuwdyr", 1554098049, 1), Post("ejuwdys", 1554098049, 0),
    Post("ejuwdyt", 1554098049, 6), Post("ejuwdyu", 1554098049, 1), Post("ejuwdyv", 1554098049, 2),
    Post("ejuwdyw", 1554098049, 1), Post("ejuwdyx", 1554098049, 4), Post("ejuwdyy", 1554098049, 5),
    Post("ejuwdyz", 1554098049, 1), Post("ejuwdz0", 1554098049, 1), Post("ejuwdz1", 1554098049, 2),
    Post("ejuwdz2", 1554098049, 1), Post("ejuwdz3", 1554098049, 8), Post("ejuwdz4", 1554098049, 1),
    Post("ejuwdz5", 1554098049, 6), Post("ejuwdz6", 1554098049, 1), Post("ejuwdz7", 1554098049, 1),
    Post("ejuwdz9", 1554098050, 1), Post("ejuwdza", 1554098050, 1), Post("ejuwdzb", 1554098050, 1),
    Post("ejuwdzc", 1554098050, 1), Post("ejuwdzd", 1554098050, 2), Post("ejuwdze", 1554098050, 2),
    Post("ejuwdzf", 1554098050, 1), Post("ejuwdzg", 1554098050, 12), Post("ejuwdzh", 1554098050, 1),
    Post("ejuwdzi", 1554098050, 10), Post("ejuwdzj", 1554098050, 1), Post("ejuwdzk", 1554098050, 10),
    Post("ejuwdzl", 1554098050, 8), Post("ejuwdzm", 1554098050, 1), Post("ejuwdzn", 1554098050, 1),
    Post("ejuwdzo", 1554098050, 1), Post("ejuwdzp", 1554098050, 2), Post("ejuwdzq", 1554098050, 1),
    Post("ejuwdzr", 1554098050, 0), Post("ejuwdzs", 1554098050, 1), Post("ejuwdzt", 1554098050, 16),
    Post("ejuwdzu", 1554098050, 0), Post("ejuwdzv", 1554098050, 1), Post("ejuwdzw", 1554098050, 4),
    Post("ejuwdzy", 1554098050, 1), Post("ejuwdzz", 1554098050, 1), Post("ejuwe00", 1554098050, 0),
    Post("ejuwe01", 1554098050, 1), Post("ejuwe02", 1554098050, 7), Post("ejuwe03", 1554098050, 1),
    Post("ejuwe04", 1554098050, 421), Post("ejuwe05", 1554098051, 2), Post("ejuwe06", 1554098051, 3),
    Post("ejuwe07", 1554098051, 2), Post("ejuwe08", 1554098051, 4), Post("ejuwe09", 1554098051, 0),
    Post("ejuwe0a", 1554098051, 2), Post("ejuwe0b", 1554098051, 5), Post("ejuwe0c", 1554098051, 1),
    Post("ejuwe0d", 1554098051, 1), Post("ejuwe0e", 1554098051, 3), Post("ejuwe0f", 1554098051, 2),
    Post("ejuwe0g", 1554098051, 1), Post("ejuwe0h", 1554098051, 1), Post("ejuwe0i", 1554098051, 91),
    Post("ejuwe0j", 1554098051, 8), Post("ejuwe0k", 1554098051, 1), Post("ejuwe0l", 1554098051, 23),
    Post("ejuwe0m", 1554098051, 3), Post("ejuwe0n", 1554098051, -3), Post("ejuwe0o", 1554098051, -20),
    Post("ejuwe0p", 1554098051, -2), Post("ejuwe0q", 1554098051, 9), Post("ejuwe0r", 1554098051, 1),
    Post("ejuwe0s", 1554098051, 2), Post("ejuwe0t", 1554098051, 1), Post("ejuwe0u", 1554098051, 11),
    Post("ejuwe0v", 1554098051, 1), Post("ejuwe0w", 1554098051, 8), Post("ejuwe0x", 1554098051, 2),
    Post("ejuwe0y", 1554098051, 2), Post("ejuwe0z", 1554098051, 7), Post("ejuwe10", 1554098051, 4),
    Post("ejuwe11", 1554098051, 1), Post("ejuwe12", 1554098051, 3), Post("ejuwe14", 1554098052, 1),
    Post("ejuwe15", 1554098052, 3), Post("ejuwe16", 1554098052, 1), Post("ejuwe17", 1554098052, 1),
    Post("ejuwe18", 1554098052, 1), Post("ejuwe19", 1554098052, 1), Post("ejuwe1a", 1554098052, 1),
    Post("ejuwe1b", 1554098052, 4), Post("ejuwe1c", 1554098052, -2), Post("ejuwe1d", 1554098052, 3),
    Post("ejuwe1e", 1554098052, 1), Post("ejuwe1f", 1554098052, -1), Post("ejuwe1g", 1554098052, 1),
    Post("ejuwe1h", 1554098052, 5), Post("ejuwe1i", 1554098052, 1), Post("ejuwe1j", 1554098052, 1),
    Post("ejuwe1k", 1554098052, 1), Post("ejuwe1l", 1554098052, 3), Post("ejuwe1m", 1554098052, 11),
    Post("ejuwe1n", 1554098052, 1), Post("ejuwe1o", 1554098052, 1), Post("ejuwe1p", 1554098052, 1),
    Post("ejuwe1q", 1554098052, 1), Post("ejuwe1r", 1554098052, 3), Post("ejuwe1s", 1554098052, 1),
    Post("ejuwe1t", 1554098052, 1), Post("ejuwe1u", 1554098052, 2), Post("ejuwe1v", 1554098052, 1),
    Post("ejuwe1w", 1554098052, 1), Post("ejuwe1x", 1554098052, 1), Post("ejuwe1y", 1554098052, 0),
    Post("ejuwe1z", 1554098052, 1), Post("ejuwe20", 1554098052, 0), Post("ejuwe21", 1554098052, 1),
    Post("ejuwe22", 1554098053, 20), Post("ejuwe23", 1554098053, 2), Post("ejuwe24", 1554098053, 5),
    Post("ejuwe25", 1554098053, 1), Post("ejuwe26", 1554098053, 9), Post("ejuwe27", 1554098053, 1),
    Post("ejuwe28", 1554098053, -9), Post("ejuwe29", 1554098053, 3), Post("ejuwe2a", 1554098053, -5),
    Post("ejuwe2b", 1554098053, 2), Post("ejuwe2c", 1554098053, 1), Post("ejuwe2e", 1554098053, 24),
    Post("ejuwe2f", 1554098053, 8), Post("ejuwe2g", 1554098053, 4), Post("ejuwe2h", 1554098053, 1),
    Post("ejuwe2i", 1554098053, 1), Post("ejuwe2j", 1554098053, 1), Post("ejuwe2k", 1554098053, 4),
    Post("ejuwe2l", 1554098053, 3), Post("ejuwe2m", 1554098053, 1), Post("ejuwe2n", 1554098053, 2),
    Post("ejuwe2o", 1554098053, 3), Post("ejuwe2p", 1554098053, 1), Post("ejuwe2q", 1554098053, 0),
    Post("ejuwe2r", 1554098053, 3), Post("ejuwe2s", 1554098053, 1), Post("ejuwe2t", 1554098053, 1),
    Post("ejuwe2u", 1554098053, 140), Post("ejuwe2v", 1554098053, 1), Post("ejuwe2w", 1554098053, 2),
    Post("ejuwe2x", 1554098053, -9), Post("ejuwe2y", 1554098053, 1), Post("ejuwe2z", 1554098053, 4),
    Post("ejuwe30", 1554098053, 1), Post("ejuwe31", 1554098053, 0), Post("ejuwe32", 1554098053, 1),
    Post("ejuwe33", 1554098053, 2), Post("ejuwe34", 1554098053, 1), Post("ejuwe35", 1554098053, 3),
    Post("ejuwe36", 1554098053, 4), Post("ejuwe37", 1554098053, 1), Post("ejuwe38", 1554098054, 3),
    Post("ejuwe39", 1554098054, 3), Post("ejuwe3a", 1554098054, 1), Post("ejuwe3b", 1554098054, 31),
    Post("ejuwe3c", 1554098054, 1), Post("ejuwe3d", 1554098054, 1), Post("ejuwe3e", 1554098054, 7),
    Post("ejuwe3f", 1554098054, 6), Post("ejuwe3g", 1554098054, 2), Post("ejuwe3h", 1554098054, 3),
    Post("ejuwe3i", 1554098054, 10), Post("ejuwe3j", 1554098054, 2), Post("ejuwe3k", 1554098054, 1),
    Post("ejuwe3l", 1554098054, 2), Post("ejuwe3m", 1554098054, 1), Post("ejuwe3n", 1554098054, 185),
    Post("ejuwe3o", 1554098054, 35), Post("ejuwe3p", 1554098054, 39), Post("ejuwe3q", 1554098054, 2),
    Post("ejuwe3r", 1554098054, -6), Post("ejuwe3s", 1554098054, 1), Post("ejuwe3t", 1554098054, 1),
    Post("ejuwe3u", 1554098054, 2), Post("ejuwe3v", 1554098054, 1), Post("ejuwe3w", 1554098054, 1),
    Post("ejuwe3x", 1554098054, 2), Post("ejuwe3y", 1554098054, 1), Post("ejuwe3z", 1554098054, 2),
    Post("ejuwe40", 1554098054, 3), Post("ejuwe41", 1554098054, 2), Post("ejuwe42", 1554098054, 1),
    Post("ejuwe43", 1554098054, 5), Post("ejuwe44", 1554098054, 6), Post("ejuwe45", 1554098054, 26),
    Post("ejuwe46", 1554098054, 2), Post("ejuwe47", 1554098054, 1), Post("ejuwe48", 1554098054, 1),
    Post("ejuwe49", 1554098055, 1), Post("ejuwe4a", 1554098055, 6), Post("ejuwe4b", 1554098055, 21),
    Post("ejuwe4c", 1554098055, 6), Post("ejuwe4d", 1554098055, 1), Post("ejuwe4e", 1554098055, 1),
    Post("ejuwe4f", 1554098055, 2), Post("ejuwe4g", 1554098055, 1), Post("ejuwe4h", 1554098055, 4),
    Post("ejuwe4i", 1554098055, 1), Post("ejuwe4j", 1554098055, 1), Post("ejuwe4k", 1554098055, 1),
    Post("ejuwe4l", 1554098055, 1), Post("ejuwe4m", 1554098055, 2), Post("ejuwe4n", 1554098055, 1),
    Post("ejuwe4o", 1554098055, 1), Post("ejuwe4p", 1554098055, 5), Post("ejuwe4q", 1554098055, 1),
    Post("ejuwe4r", 1554098055, 1), Post("ejuwe4s", 1554098055, 121), Post("ejuwe4t", 1554098055, -11),
    Post("ejuwe4u", 1554098055, 2), Post("ejuwe4v", 1554098055, 0), Post("ejuwe4w", 1554098055, 1),
    Post("ejuwe4x", 1554098055, 34), Post("ejuwe4y", 1554098055, 1), Post("ejuwe4z", 1554098055, 14),
    Post("ejuwe50", 1554098055, -14), Post("ejuwe51", 1554098055, 6), Post("ejuwe52", 1554098056, 8),
    Post("ejuwe53", 1554098056, 2), Post("ejuwe54", 1554098056, 5), Post("ejuwe55", 1554098056, 2),
    Post("ejuwe56", 1554098056, 1), Post("ejuwe57", 1554098056, 1), Post("ejuwe58", 1554098056, 2),
    Post("ejuwe59", 1554098056, 2), Post("ejuwe5a", 1554098056, 1), Post("ejuwe5b", 1554098056, 1),
    Post("ejuwe5c", 1554098056, 3), Post("ejuwe5d", 1554098056, 1), Post("ejuwe5e", 1554098056, 2),
    Post("ejuwe5f", 1554098056, 1), Post("ejuwe5g", 1554098056, -5), Post("ejuwe5h", 1554098056, 1),
    Post("ejuwe5i", 1554098056, -2), Post("ejuwe5k", 1554098056, -2), Post("ejuwe5l", 1554098056, -3),
    Post("ejuwe5m", 1554098056, 1), Post("ejuwe5n", 1554098056, 2), Post("ejuwe5o", 1554098056, 1),
    Post("ejuwe5p", 1554098056, 2), Post("ejuwe5q", 1554098056, 1), Post("ejuwe5r", 1554098056, 1),
    Post("ejuwe5s", 1554098056, 4), Post("ejuwe5t", 1554098056, 1), Post("ejuwe5u", 1554098056, 1),
    Post("ejuwe5v", 1554098056, 90), Post("ejuwe5w", 1554098056, 2), Post("ejuwe5x", 1554098056, -5),
    Post("ejuwe5y", 1554098056, 3), Post("ejuwe5z", 1554098056, 1), Post("ejuwe60", 1554098056, 1),
    Post("ejuwe61", 1554098056, 1), Post("ejuwe62", 1554098057, 1), Post("ejuwe63", 1554098057, 1),
    Post("ejuwe64", 1554098057, 1), Post("ejuwe65", 1554098057, 1), Post("ejuwe66", 1554098057, 1),
    Post("ejuwe67", 1554098057, 0), Post("ejuwe68", 1554098057, 2), Post("ejuwe69", 1554098057, 1),
    Post("ejuwe6a", 1554098057, 23), Post("ejuwe6b", 1554098057, 2), Post("ejuwe6c", 1554098057, 2),
    Post("ejuwe6d", 1554098057, 1), Post("ejuwe6e", 1554098057, 1), Post("ejuwe6f", 1554098057, 1),
    Post("ejuwe6g", 1554098057, 41), Post("ejuwe6h", 1554098057, 2), Post("ejuwe6i", 1554098057, 1),
    Post("ejuwe6j", 1554098057, 3), Post("ejuwe6k", 1554098057, 1), Post("ejuwe6l", 1554098057, 2),
    Post("ejuwe6m", 1554098057, 7), Post("ejuwe6n", 1554098057, 17), Post("ejuwe6o", 1554098057, 2),
    Post("ejuwe6p", 1554098057, 4), Post("ejuwe6q", 1554098058, 2), Post("ejuwe6r", 1554098058, 1),
    Post("ejuwe6s", 1554098058, 2), Post("ejuwe6t", 1554098058, 2), Post("ejuwe6u", 1554098058, 1),
    Post("ejuwe6v", 1554098058, 0), Post("ejuwe6w", 1554098058, 93), Post("ejuwe6x", 1554098058, 1),
    Post("ejuwe6y", 1554098058, 1), Post("ejuwe6z", 1554098058, 1), Post("ejuwe70", 1554098058, 3),
    Post("ejuwe71", 1554098058, 3), Post("ejuwe72", 1554098058, 2), Post("ejuwe73", 1554098058, 1),
    Post("ejuwe74", 1554098058, 1), Post("ejuwe75", 1554098058, 1), Post("ejuwe76", 1554098058, 1),
    Post("ejuwe77", 1554098058, 1), Post("ejuwe78", 1554098058, 2), Post("ejuwe79", 1554098058, 1),
    Post("ejuwe7a", 1554098058, 1), Post("ejuwe7b", 1554098058, 32), Post("ejuwe7c", 1554098058, 1),
    Post("ejuwe7d", 1554098058, 14), Post("ejuwe7e", 1554098058, 6), Post("ejuwe7f", 1554098058, 1),
    Post("ejuwe7g", 1554098058, 2), Post("ejuwe7h", 1554098058, 1), Post("ejuwe7i", 1554098058, 2),
    Post("ejuwe7j", 1554098058, 173), Post("ejuwe7k", 1554098058, 54), Post("ejuwe7l", 1554098058, 3),
    Post("ejuwe7m", 1554098058, 1), Post("ejuwe7n", 1554098058, 2), Post("ejuwe7o", 1554098058, 6),
    Post("ejuwe7p", 1554098058, 1), Post("ejuwe7q", 1554098058, 1), Post("ejuwe7r", 1554098058, 1),
    Post("ejuwe7s", 1554098058, 6), Post("ejuwe7u", 1554098059, 1), Post("ejuwe7v", 1554098059, 3),
    Post("ejuwe7w", 1554098059, 5), Post("ejuwe7x", 1554098059, 8), Post("ejuwe7y", 1554098059, 1),
    Post("ejuwe7z", 1554098059, 2), Post("ejuwe80", 1554098059, 6), Post("ejuwe81", 1554098059, 2),
    Post("ejuwe82", 1554098059, 1), Post("ejuwe83", 1554098059, 11), Post("ejuwe84", 1554098059, 1),
    Post("ejuwe85", 1554098059, 2), Post("ejuwe86", 1554098059, 1), Post("ejuwe87", 1554098059, 1),
    Post("ejuwe88", 1554098059, 3), Post("ejuwe89", 1554098059, 1), Post("ejuwe8a", 1554098059, 1),
    Post("ejuwe8b", 1554098059, 3), Post("ejuwe8c", 1554098059, 2), Post("ejuwe8d", 1554098059, 2),
    Post("ejuwe8e", 1554098059, 3), Post("ejuwe8f", 1554098059, 2), Post("ejuwe8g", 1554098060, 2),
    Post("ejuwe8h", 1554098060, 1), Post("ejuwe8i", 1554098060, 5), Post("ejuwe8j", 1554098060, 0),
    Post("ejuwe8k", 1554098060, 1), Post("ejuwe8l", 1554098060, 5), Post("ejuwe8m", 1554098060, 11),
    Post("ejuwe8n", 1554098060, 2), Post("ejuwe8o", 1554098060, 27), Post("ejuwe8q", 1554098060, 2),
    Post("ejuwe8r", 1554098060, 2), Post("ejuwe8s", 1554098060, 7), Post("ejuwe8t", 1554098060, 13),
    Post("ejuwe8u", 1554098060, 6), Post("ejuwe8v", 1554098060, 2), Post("ejuwe8w", 1554098060, 1),
    Post("ejuwe8x", 1554098060, 1), Post("ejuwe8y", 1554098060, -126), Post("ejuwe8z", 1554098060, 2),
    Post("ejuwe90", 1554098060, 14), Post("ejuwe91", 1554098060, 1), Post("ejuwe92", 1554098060, 2),
    Post("ejuwe93", 1554098060, -12), Post("ejuwe94", 1554098060, 1), Post("ejuwe95", 1554098060, 1),
    Post("ejuwe96", 1554098060, 3), Post("ejuwe97", 1554098060, 1), Post("ejuwe98", 1554098060, -11),
    Post("ejuwe99", 1554098060, 9)
};

// =========================================================
//              AUTOMATED TESTING FUNCTIONS
// =========================================================

// Generic function to run ADD operation on any dataset
template <typename T>
void executeBatchAdd(T* tree, double& total_add, const vector<Post>& dataset, string label)
{
    if (!tree) return;

    cout << "   [TEST] " << label << " (" << dataset.size() << " entries)..." << endl;
    Timer t_add("Test: Batch Add");
    for (const auto& p : dataset) {
        tree->addPost(p.postid, p.timestamp, p.score);
    }
    total_add += t_add.stop();
}

// Generic function to run LIKE operation on any dataset
template <typename T>
void executeBatchLike(T* tree, double& total_like, const vector<Post>& dataset)
{
    if (!tree) return;
    Timer t_like("Test: Batch Like");
    for (const auto& p : dataset) {
        tree->likePost(p.postid);
    }
    total_like += t_like.stop();
}

// Generic function to run DELETE operation on any dataset
template <typename T>
void executeBatchDelete(T* tree, double& total_delete, const vector<Post>& dataset)
{
    if (!tree) return;
    Timer t_del("Test: Batch Delete");
    for (const auto& p : dataset) {
        tree->deletePost(p.postid);
    }
    total_delete += t_del.stop();
}

// ---------------------------------------------------------
// WRAPPERS FOR MAIN
// ---------------------------------------------------------

// 1. Run tests on SMALL Dataset
template<typename T>
void runPerformanceTests(T* tree,
    double& t_add, double& t_like, double& t_del,
    double& t_pop, double& t_rec)
{
    executeBatchAdd(tree, t_add, TEST_DATASET, "Small Batch Add");
    executeBatchLike(tree, t_like, TEST_DATASET);

    // Standard ops
    Timer t_p("Test: Get Most Popular");
    tree->getMostPopular();
    t_pop += t_p.stop();

    Timer t_r("Test: Get Recent");
    tree->getMostRecent(100);
    t_rec += t_r.stop();

    executeBatchDelete(tree, t_del, TEST_DATASET);
    cout << "   >> Small Test Cycle Complete." << endl;
}

// 2. Run tests on LARGE Dataset
template<typename T>
void runPerformanceTests_Large(T* tree,
    double& t_add, double& t_like, double& t_del,
    double& t_pop, double& t_rec)
{
    executeBatchAdd(tree, t_add, TEST_DATASET_LARGE, "Large Batch Add");
    executeBatchLike(tree, t_like, TEST_DATASET_LARGE);

    // Standard ops
    Timer t_p("Test: Get Most Popular");
    tree->getMostPopular();
    t_pop += t_p.stop();

    Timer t_r("Test: Get Recent");
    tree->getMostRecent(100);
    t_rec += t_r.stop();

    executeBatchDelete(tree, t_del, TEST_DATASET_LARGE);
    cout << "   >> Large Test Cycle Complete." << endl;
}

// =========================================================
//              AUTOMATED TESTING FUNCTIONS
// =========================================================

// 1. Test ADD (Inserts the hardcoded dataset)
template <typename T>
void testAddPost(T* tree, double& total_add)
{
    if (!tree) return;

    cout << "   [TEST] Adding " << TEST_DATASET_LARGE.size() << " test entries..." << endl;

    Timer t_add("Test: Batch Add Post");
    for (const auto& p : TEST_DATASET_LARGE)
    {
        tree->addPost(p.postid, p.timestamp, p.score);
    }
    total_add += t_add.stop();
}

// 2. Test LIKE (Likes every post in the hardcoded dataset)
template <typename T>
void testLikePost(T* tree, double& total_like)
{
    if (!tree) return;

    cout << "   [TEST] Liking " << TEST_DATASET_LARGE.size() << " test entries..." << endl;

    Timer t_like("Test: Batch Like Post");
    for (const auto& p : TEST_DATASET_LARGE)
    {
        tree->likePost(p.postid);
    }
    total_like += t_like.stop();
}

// 3. Test DELETE (Deletes every post in the hardcoded dataset)
template <typename T>
void testDeletePost(T* tree, double& total_delete)
{
    if (!tree) return;

    cout << "   [TEST] Deleting " << TEST_DATASET_LARGE.size() << " test entries..." << endl;

    Timer t_del("Test: Batch Delete Post");
    for (const auto& p : TEST_DATASET_LARGE)
    {
        tree->deletePost(p.postid);
    }
    total_delete += t_del.stop();
}

// 4. Test GET MOST POPULAR
template <typename T>
void testGetMostPopular(T* tree, double& total_pop)
{
    if (!tree) return;
    cout << "   [TEST] Getting Most Popular Post..." << endl;

    Timer t_pop("Test: Get Most Popular");
    for (int i = 0; i < TEST_DATASET_LARGE.size(); i++)
        auto* node = tree->getMostPopular();
    total_pop += t_pop.stop();
}

// 5. Test GET MOST RECENT (k=10)
template <typename T>
void testGetMostRecent(T* tree, double& total_recent)
{
    if (!tree) return;
	cout << "   [TEST] Getting Most Recent k Posts..." << endl;

    Timer t_rec("Test: Get Recent (k=100)");
    for (int i = 0; i < 100; i++)
        vector<Post> res = tree->getMostRecent(100);
    total_recent += t_rec.stop();
}

// 6. Test SEARCH
template <typename T>
void testSearchPost(T* tree, double& total_search)
{
    if (!tree) return;

    cout << "   [TEST] Searching " << TEST_DATASET_LARGE.size() << " test entries..." << endl;

    Timer t_search("Test: Batch Search Post");
    for (const auto& p : TEST_DATASET_LARGE)
        tree->searchPost(p.timestamp, p.postid);
    total_search += t_search.stop();
}

// Wrapper to run ALL tests at once
template<typename T>
void runAllTests(T* tree,
    double& t_add, double& t_like, double& t_del,
    double& t_pop, double& t_rec, double& t_search)
{
    testAddPost(tree, t_add);
    testLikePost(tree, t_like);
    testGetMostPopular(tree, t_pop);
    testGetMostRecent(tree, t_rec);
    testSearchPost(tree, t_search);
    testDeletePost(tree, t_del);
    testAddPost(tree, t_add);

	cout << "   [TEST] All operations completed.\n" << endl;
}