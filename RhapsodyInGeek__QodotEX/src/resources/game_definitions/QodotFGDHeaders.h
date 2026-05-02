#ifndef QODOT_FGD_HEADERS_H
#define QODOT_FGD_HEADERS_H

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/classes/script.hpp>
#include <godot_cpp/classes/packed_scene.hpp>

class QodotFGDClass : public Resource
{
	GDCLASS(QodotFGDClass, Resource)
protected:
	// Class Options
	String classname = "";
	String description = "";
	bool qodot_internal = false;
	TypedArray<QodotFGDClass> base_classes = TypedArray<QodotFGDClass>();
	Dictionary class_properties = Dictionary();
	Dictionary class_property_descriptions = Dictionary();
	Dictionary meta_properties = Dictionary();

	// Node Options
	String node_class = "";
	bool transient_node = false;

	static void _bind_methods();
public:
	String prefix = "";

	QodotFGDClass();
	~QodotFGDClass();

	// Class Options
	void set_classname(String _classname); String get_classname();
	void set_description(String _description); String get_description();
	void set_qodot_internal(bool is_internal); bool get_qodot_internal();
	void set_base_classes(TypedArray<QodotFGDClass> _base_classes); TypedArray<QodotFGDClass> get_base_classes();
	void set_class_properties(Dictionary _class_properties); Dictionary get_class_properties();
	void set_class_property_descriptions(Dictionary _class_property_descriptions); Dictionary get_class_property_descriptions();
	void set_meta_properties(Dictionary _meta_properties); Dictionary get_meta_properties();

	// Node Options
	void set_node_class(String _node_class); String get_node_class();
	void set_transient_node(bool is_transient); bool get_transient_node();

	String build_def_text();
};


class QodotFGDBaseClass : public QodotFGDClass
{
	GDCLASS(QodotFGDBaseClass, QodotFGDClass)
protected:
	static void _bind_methods();
public:
	QodotFGDBaseClass();
	~QodotFGDBaseClass();
};


// Brush entity class definition resource.
class QodotFGDSolidClass : public QodotFGDClass
{
	GDCLASS(QodotFGDSolidClass, QodotFGDClass)
public:
	enum SpawnType {
		WORLDSPAWN, // Is worldspawn
		MERGE_WORLDSPAWN, // Should be combined with worldspawn
		ENTITY, // Is its own separate entity
		GROUP // Is a group
	};

	enum CollisionShapeType {
		NONE, // Should have no collision shape
		CONVEX, // Should have a convex collision shape
		CONCAVE // Should have a concave collision shape
	};
private:
	// Spawn
	// Controls whether a given SolidClass is the worldspawn, is combined with the worldspawn, or is spawned as its own free-standing entity
	SpawnType spawn_type = SpawnType::ENTITY;

	// Visual Build
	// Controls whether a visual mesh is built for this SolidClass
	bool build_visuals = true;

	// Collision Build
	// Controls how collisions are built for this SolidClass
	CollisionShapeType collision_shape_type = CollisionShapeType::CONVEX;

	// Scripting
	// The script file to associate with this SolidClass
	// On building the map, this will be attached to any brush entities created via this classname
	Ref<Script> script_class;
protected:
	static void _bind_methods();
public:
	QodotFGDSolidClass();
	~QodotFGDSolidClass();

	void set_spawn_type(SpawnType _spawn_type); SpawnType get_spawn_type();
	void set_build_visuals(bool _build_visuals); bool get_build_visuals();
	void set_collision_shape_type(CollisionShapeType _collision_shape_type); CollisionShapeType get_collision_shape_type();
	void set_script_class(Ref<Script> _script_class); Ref<Script> get_script_class();
};


// Point class entity definition resource
class QodotFGDPointClass : public QodotFGDClass
{
	GDCLASS(QodotFGDPointClass, QodotFGDClass)
private:
	// Scene
	// The scene file to associate with this PointClass
	// On building the map, this scene will be instanced into the scene tree
	Ref<PackedScene> scene_file;

	// Scripting
	// The script file to associate with this PointClass
	// On building the map, this will be attached to any brush entities created
	// via this classname if no scene_file is specified
	Ref<Script> script_class;
protected:
	static void _bind_methods();
public:
	QodotFGDPointClass();
	~QodotFGDPointClass();

	void set_scene_file(Ref<PackedScene> _scene_file); Ref<PackedScene> get_scene_file();
	void set_script_class(Ref<Script> _script_class); Ref<Script> get_script_class();
};


/*
QODOT FGD FILE
A resource used to express a set of entity definitions that can be exported
*/
class QodotFGDFile : public Resource
{
	GDCLASS(QodotFGDFile, Resource)
private:
	bool export_file = false;
	String target_folder;
	String fgd_name = "Qodot";
	TypedArray<QodotFGDFile> base_fgd_files = TypedArray<QodotFGDFile>();
	TypedArray<QodotFGDClass> entity_definitions = TypedArray<QodotFGDClass>();

	static void _bind_methods();
public:
	QodotFGDFile();
	~QodotFGDFile();

	void set_export_file(bool _export_file); bool get_export_file();
	void do_export_file();
	void set_target_folder(String _target_folder); String get_target_folder();
	void set_fgd_name(String _fgd_name); String get_fgd_name();
	void set_base_fgd_files(TypedArray<QodotFGDFile> _base_fgd_files); TypedArray<QodotFGDFile> get_base_fgd_files();
	void set_entity_definitions(TypedArray<QodotFGDClass> _entity_definitions); TypedArray<QodotFGDClass> get_entity_definitions();

	String build_class_text();
	TypedArray<QodotFGDClass> get_fgd_classes();
	Dictionary build_entity_definitions();
	TypedArray<QodotFGDClass> _generate_base_class_list(Ref<QodotFGDClass> entity_def, TypedArray<String> visited_base_classes = TypedArray<String>());
};

#endif // !QODOT_FGD_HEADERS_H
