#include "../core/Qodot.h"

QuakeMapFile::QuakeMapFile() {}
QuakeMapFile::~QuakeMapFile() {}

void QuakeMapFile::set_revision(int _revision) { revision = _revision; }
int QuakeMapFile::get_revision() { return revision; }

void QuakeMapFile::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_revision", "revision"), &QuakeMapFile::set_revision);
	ClassDB::bind_method(D_METHOD("get_revision"), &QuakeMapFile::get_revision);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "revision"), "set_revision", "get_revision");
}