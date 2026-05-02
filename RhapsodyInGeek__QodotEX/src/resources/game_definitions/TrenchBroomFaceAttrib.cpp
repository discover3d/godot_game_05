#include "../../core/Qodot.h"

TrenchBroomFaceAttrib::TrenchBroomFaceAttrib() {}
TrenchBroomFaceAttrib::~TrenchBroomFaceAttrib() {}
void TrenchBroomFaceAttrib::set_attrib_name(String _attrib_name) { attrib_name = _attrib_name; }
String TrenchBroomFaceAttrib::get_attrib_name() { return attrib_name; }
void TrenchBroomFaceAttrib::set_attrib_description(String _attrib_description) { attrib_description = _attrib_description; }
String TrenchBroomFaceAttrib::get_attrib_description() { return attrib_description; }

void TrenchBroomFaceAttrib::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_attrib_name", "attrib_name"), &TrenchBroomFaceAttrib::set_attrib_name);
	ClassDB::bind_method(D_METHOD("get_attrib_name"), &TrenchBroomFaceAttrib::get_attrib_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "attrib_name"), "set_attrib_name", "get_attrib_name");

	ClassDB::bind_method(D_METHOD("set_attrib_description", "attrib_description"), &TrenchBroomFaceAttrib::set_attrib_description);
	ClassDB::bind_method(D_METHOD("get_attrib_description"), &TrenchBroomFaceAttrib::get_attrib_description);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "attrib_description"), "set_attrib_description", "get_attrib_description");
}