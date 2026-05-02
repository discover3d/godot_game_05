#include "../core/Qodot.h"

QuakePaletteFile::QuakePaletteFile() {}
QuakePaletteFile::~QuakePaletteFile() {}

void QuakePaletteFile::set_colors(PackedColorArray _colors) { colors = colors; }
PackedColorArray QuakePaletteFile::get_colors() {	return colors; }

void QuakePaletteFile::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_colors", "colors"), &QuakePaletteFile::set_colors);
	ClassDB::bind_method(D_METHOD("get_colors"), &QuakePaletteFile::get_colors);
	ADD_PROPERTY(PropertyInfo(Variant::PACKED_COLOR_ARRAY, "colors"), "set_colors", "get_colors");
}