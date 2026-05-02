#include "../core/Qodot.h"

QodotWorldspawnLayer::QodotWorldspawnLayer() {
	set_name("Worldspawn Layer");
}
QodotWorldspawnLayer::~QodotWorldspawnLayer() {}

void QodotWorldspawnLayer::set_worldspawn_name(String _worldspawn_name) { worldspawn_name = _worldspawn_name; }
String QodotWorldspawnLayer::get_worldspawn_name() { return worldspawn_name; }
void QodotWorldspawnLayer::set_texture(String _texture) { texture = _texture; }
String QodotWorldspawnLayer::get_texture() { return texture; }
void QodotWorldspawnLayer::set_node_class(String _node_class) { node_class = _node_class; }
String QodotWorldspawnLayer::get_node_class() { return node_class; }
void QodotWorldspawnLayer::set_build_visuals(bool _build_visuals) { build_visuals = _build_visuals; }
bool QodotWorldspawnLayer::get_build_visuals() { return build_visuals; }
void QodotWorldspawnLayer::set_collision_shape_type(QodotFGDSolidClass::CollisionShapeType _collision_shape_type) { collision_shape_type = _collision_shape_type; }
QodotFGDSolidClass::CollisionShapeType QodotWorldspawnLayer::get_collision_shape_type() { return collision_shape_type; }
void QodotWorldspawnLayer::set_script_class(Ref<Script> _script_class) { script_class = _script_class; }
Ref<Script> QodotWorldspawnLayer::get_script_class() { return script_class; }

void QodotWorldspawnLayer::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_worldspawn_name", "worldspawn_name"), &QodotWorldspawnLayer::set_worldspawn_name);
	ClassDB::bind_method(D_METHOD("get_worldspawn_name"), &QodotWorldspawnLayer::get_worldspawn_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "worldspawn_name"), "set_worldspawn_name", "get_worldspawn_name");

	ClassDB::bind_method(D_METHOD("set_texture", "texture"), &QodotWorldspawnLayer::set_texture);
	ClassDB::bind_method(D_METHOD("get_texture"), &QodotWorldspawnLayer::get_texture);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "texture"), "set_texture", "get_texture");

	ClassDB::bind_method(D_METHOD("set_node_class", "node_class"), &QodotWorldspawnLayer::set_node_class);
	ClassDB::bind_method(D_METHOD("get_node_class"), &QodotWorldspawnLayer::get_node_class);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "node_class"), "set_node_class", "get_node_class");

	ClassDB::bind_method(D_METHOD("set_build_visuals", "build_visuals"), &QodotWorldspawnLayer::set_build_visuals);
	ClassDB::bind_method(D_METHOD("get_build_visuals"), &QodotWorldspawnLayer::get_build_visuals);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "build_visuals"), "set_build_visuals", "get_build_visuals");

	ClassDB::bind_method(D_METHOD("set_collision_shape_type", "collision_shape_type"), &QodotWorldspawnLayer::set_collision_shape_type);
	ClassDB::bind_method(D_METHOD("get_collision_shape_type"), &QodotWorldspawnLayer::get_collision_shape_type);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "collision_shape_type", PROPERTY_HINT_ENUM, "None,Convex,Concave"), "set_collision_shape_type", "get_collision_shape_type");

	ClassDB::bind_method(D_METHOD("set_script_class", "script_class"), &QodotWorldspawnLayer::set_script_class);
	ClassDB::bind_method(D_METHOD("get_script_class"), &QodotWorldspawnLayer::get_script_class);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "script_class", PROPERTY_HINT_RESOURCE_TYPE, "Script"), "set_script_class", "get_script_class");
}