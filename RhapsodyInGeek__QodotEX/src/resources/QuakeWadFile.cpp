#include "../core/Qodot.h"

QuakeWadFile::QuakeWadFile() {}
QuakeWadFile::~QuakeWadFile() {}

void QuakeWadFile::set_textures(Dictionary _textures) { textures = _textures; }
Dictionary QuakeWadFile::get_textures() { return textures; }

void QuakeWadFile::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_textures", "textures"), &QuakeWadFile::set_textures);
	ClassDB::bind_method(D_METHOD("get_textures"), &QuakeWadFile::get_textures);
	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "textures"), "set_textures", "get_textures");
}