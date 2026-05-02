#include "../../core/Qodot.h"
#include <godot_cpp/classes/json.hpp>

TrenchBroomFaceAttribDefaults::TrenchBroomFaceAttribDefaults() {}
TrenchBroomFaceAttribDefaults::~TrenchBroomFaceAttribDefaults() {}

void TrenchBroomFaceAttribDefaults::set_texture_name(String _texture_name) { texture_name = _texture_name; }
String TrenchBroomFaceAttribDefaults::get_texture_name() { return texture_name; }
void TrenchBroomFaceAttribDefaults::set_offset(Vector2 _offset) { offset = _offset; }
Vector2 TrenchBroomFaceAttribDefaults::get_offset() { return offset; }
void TrenchBroomFaceAttribDefaults::set_scale(Vector2 _scale) { scale = _scale; }
Vector2 TrenchBroomFaceAttribDefaults::get_scale() { return scale; }
void TrenchBroomFaceAttribDefaults::set_rotation(float _rotation) { rotation = _rotation; }
float TrenchBroomFaceAttribDefaults::get_rotation() { return rotation; }
void TrenchBroomFaceAttribDefaults::set_surface_contents(PackedStringArray _surface_contents) { surface_contents = _surface_contents; }
PackedStringArray TrenchBroomFaceAttribDefaults::get_surface_contents() { return surface_contents; }
void TrenchBroomFaceAttribDefaults::set_surface_flags(PackedStringArray _surface_flags) { surface_flags = _surface_flags; }
PackedStringArray TrenchBroomFaceAttribDefaults::get_surface_flags() { return surface_flags; }
void TrenchBroomFaceAttribDefaults::set_surface_value(float _surface_value) { surface_value = _surface_value; }
float TrenchBroomFaceAttribDefaults::get_surface_value() { return surface_value; }
void TrenchBroomFaceAttribDefaults::set_color(Color _color) { color = _color; }
Color TrenchBroomFaceAttribDefaults::get_color() { return color; }

String TrenchBroomFaceAttribDefaults::_to_string() {
	Dictionary export_object = Dictionary();
	Array arr = Array();

	export_object["texture_name"] = texture_name;

	arr.append(offset.x);
	arr.append(offset.y);
	export_object["offset"] = arr;

	arr.clear();
	arr.append(scale.x);
	arr.append(scale.y);
	export_object["scale"] = arr;

	export_object["rotation"] = rotation;

	if (!surface_contents.is_empty())
		export_object["surface_contents"] = surface_contents;
	
	if (!surface_flags.is_empty())
		export_object["surface_flags"] = surface_flags;

	export_object["surface_value"] = surface_value;

	arr.clear();
	arr.append(color.r);
	arr.append(color.g);
	arr.append(color.b);
	arr.append(color.a);
	export_object["color"] = String("{0} {1} {2} {3}").format(arr);

	return JSON::stringify(export_object, "\t");
}

void TrenchBroomFaceAttribDefaults::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_texture_name", "texture_name"), &TrenchBroomFaceAttribDefaults::set_texture_name);
	ClassDB::bind_method(D_METHOD("get_texture_name"), &TrenchBroomFaceAttribDefaults::get_texture_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "texture_name"), "set_texture_name", "get_texture_name");

	ClassDB::bind_method(D_METHOD("set_offset", "offset"), &TrenchBroomFaceAttribDefaults::set_offset);
	ClassDB::bind_method(D_METHOD("get_offset"), &TrenchBroomFaceAttribDefaults::get_offset);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "offset"), "set_offset", "get_offset");

	ClassDB::bind_method(D_METHOD("set_scale", "scale"), &TrenchBroomFaceAttribDefaults::set_scale);
	ClassDB::bind_method(D_METHOD("get_scale"), &TrenchBroomFaceAttribDefaults::get_scale);
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "scale"), "set_scale", "get_scale");

	ClassDB::bind_method(D_METHOD("set_rotation", "rotation"), &TrenchBroomFaceAttribDefaults::set_rotation);
	ClassDB::bind_method(D_METHOD("get_rotation"), &TrenchBroomFaceAttribDefaults::get_rotation);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "rotation"), "set_rotation", "get_rotation");

	ClassDB::bind_method(D_METHOD("set_surface_contents", "surface_contents"), &TrenchBroomFaceAttribDefaults::set_surface_contents);
	ClassDB::bind_method(D_METHOD("get_surface_contents"), &TrenchBroomFaceAttribDefaults::get_surface_contents);
	ADD_PROPERTY(PropertyInfo(Variant::PACKED_STRING_ARRAY, "surface_contents"), "set_surface_contents", "get_surface_contents");

	ClassDB::bind_method(D_METHOD("set_surface_flags", "surface_flags"), &TrenchBroomFaceAttribDefaults::set_surface_flags);
	ClassDB::bind_method(D_METHOD("get_surface_flags"), &TrenchBroomFaceAttribDefaults::get_surface_flags);
	ADD_PROPERTY(PropertyInfo(Variant::PACKED_STRING_ARRAY, "surface_flags"), "set_surface_flags", "get_surface_flags");

	ClassDB::bind_method(D_METHOD("set_surface_value", "surface_value"), &TrenchBroomFaceAttribDefaults::set_surface_value);
	ClassDB::bind_method(D_METHOD("get_surface_value"), &TrenchBroomFaceAttribDefaults::get_surface_value);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "surface_value"), "set_surface_value", "get_surface_value");

	ClassDB::bind_method(D_METHOD("set_color", "color"), &TrenchBroomFaceAttribDefaults::set_color);
	ClassDB::bind_method(D_METHOD("get_color"), &TrenchBroomFaceAttribDefaults::get_color);
	ADD_PROPERTY(PropertyInfo(Variant::COLOR, "color"), "set_color", "get_color");
}