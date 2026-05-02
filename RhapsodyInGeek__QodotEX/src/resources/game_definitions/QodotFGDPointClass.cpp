#include "../../core/Qodot.h"

QodotFGDPointClass::QodotFGDPointClass() {
	prefix = "@PointClass";
}

QodotFGDPointClass::~QodotFGDPointClass() {}

void QodotFGDPointClass::set_scene_file(Ref<PackedScene> _scene_file) { scene_file = _scene_file; }
Ref<PackedScene> QodotFGDPointClass::get_scene_file() { return scene_file; }
void QodotFGDPointClass::set_script_class(Ref<Script> _script_class) { script_class = _script_class; }
Ref<Script> QodotFGDPointClass::get_script_class() { return script_class; }

void QodotFGDPointClass::_bind_methods() {
	ADD_GROUP("Scene", "");

	ClassDB::bind_method(D_METHOD("set_scene_file", "scene_file"), &QodotFGDPointClass::set_scene_file);
	ClassDB::bind_method(D_METHOD("get_scene_file"), &QodotFGDPointClass::get_scene_file);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "scene_file", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_scene_file", "get_scene_file");

	ClassDB::bind_method(D_METHOD("set_script_class", "script_class"), &QodotFGDPointClass::set_script_class);
	ClassDB::bind_method(D_METHOD("get_script_class"), &QodotFGDPointClass::get_script_class);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "script_class", PROPERTY_HINT_RESOURCE_TYPE, "Script"), "set_script_class", "get_script_class");
}