#include "../../core/Qodot.h"

QodotFGDSolidClass::QodotFGDSolidClass() {
	prefix = "@SolidClass";
}

QodotFGDSolidClass::~QodotFGDSolidClass() {}

void QodotFGDSolidClass::set_spawn_type(SpawnType _spawn_type) { spawn_type = _spawn_type; }
QodotFGDSolidClass::SpawnType QodotFGDSolidClass::get_spawn_type() { return spawn_type; }
void QodotFGDSolidClass::set_build_visuals(bool _build_visuals) { build_visuals = _build_visuals; }
bool QodotFGDSolidClass::get_build_visuals() { return build_visuals; }
void QodotFGDSolidClass::set_collision_shape_type(CollisionShapeType _collision_shape_type) { collision_shape_type = _collision_shape_type; }
QodotFGDSolidClass::CollisionShapeType QodotFGDSolidClass::get_collision_shape_type() { return collision_shape_type; }
void QodotFGDSolidClass::set_script_class(Ref<Script> _script_class) { script_class = _script_class; }
Ref<Script> QodotFGDSolidClass::get_script_class() { return script_class; }

void QodotFGDSolidClass::_bind_methods() {
	BIND_ENUM_CONSTANT(SpawnType::WORLDSPAWN);
	BIND_ENUM_CONSTANT(SpawnType::MERGE_WORLDSPAWN);
	BIND_ENUM_CONSTANT(SpawnType::ENTITY);
	BIND_ENUM_CONSTANT(SpawnType::GROUP);

	BIND_ENUM_CONSTANT(CollisionShapeType::NONE);
	BIND_ENUM_CONSTANT(CollisionShapeType::CONVEX);
	BIND_ENUM_CONSTANT(CollisionShapeType::CONCAVE);

	ADD_GROUP("Spawn", "");
	ClassDB::bind_method(D_METHOD("set_spawn_type", "spawn_type"), &QodotFGDSolidClass::set_spawn_type);
	ClassDB::bind_method(D_METHOD("get_spawn_type"), &QodotFGDSolidClass::get_spawn_type);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "spawn_type", PROPERTY_HINT_ENUM, "Worldspawn,Merge Worldspawn,Entity,Group"), "set_spawn_type", "get_spawn_type");

	ADD_GROUP("Visual Build", "");
	ClassDB::bind_method(D_METHOD("set_build_visuals", "build_visuals"), &QodotFGDSolidClass::set_build_visuals);
	ClassDB::bind_method(D_METHOD("get_build_visuals"), &QodotFGDSolidClass::get_build_visuals);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "build_visuals"), "set_build_visuals", "get_build_visuals");

	ADD_GROUP("Collision Build", "");
	ClassDB::bind_method(D_METHOD("set_collision_shape_type", "collision_shape_type"), &QodotFGDSolidClass::set_collision_shape_type);
	ClassDB::bind_method(D_METHOD("get_collision_shape_type"), &QodotFGDSolidClass::get_collision_shape_type);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "collision_shape_type", PROPERTY_HINT_ENUM, "None,Convex,Concave"), "set_collision_shape_type", "get_collision_shape_type");

	ADD_GROUP("Scripting", "");
	ClassDB::bind_method(D_METHOD("set_script_class", "script_class"), &QodotFGDSolidClass::set_script_class);
	ClassDB::bind_method(D_METHOD("get_script_class"), &QodotFGDSolidClass::get_script_class);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "script_class", PROPERTY_HINT_RESOURCE_TYPE, "Script"), "set_script_class", "get_script_class");
}