#ifndef QODOT_RESOURCES_H
#define QODOT_RESOURCES_H

class QuakeMapFile : Resource
{
	GDCLASS(QuakeMapFile, Resource)
private:
	int revision = 0;
	static void _bind_methods();
public:
	QuakeMapFile();
	~QuakeMapFile();
	void set_revision(int _revision);
	int get_revision();
};


class QuakePaletteFile : Resource
{
	GDCLASS(QuakePaletteFile, Resource)
private:
	PackedColorArray colors = PackedColorArray();
	static void _bind_methods();
public:
	QuakePaletteFile();
	~QuakePaletteFile();
	void set_colors(PackedColorArray _colors);
	PackedColorArray get_colors();
};


class QuakeWadFile : Resource
{
	GDCLASS(QuakeWadFile, Resource)
private:
	Dictionary textures = Dictionary();
	static void _bind_methods();
public:
	QuakeWadFile();
	~QuakeWadFile();
	void set_textures(Dictionary _textures);
	Dictionary get_textures();
};


class QodotWorldspawnLayer : Resource
{
	GDCLASS(QodotWorldspawnLayer, Resource)
private:
	String worldspawn_name = "";
	String texture = "";
	String node_class = "";
	bool build_visuals = true;
	QodotFGDSolidClass::CollisionShapeType collision_shape_type = QodotFGDSolidClass::CollisionShapeType::CONVEX;
	Ref<Script> script_class;

	static void _bind_methods();
public:
	QodotWorldspawnLayer();
	~QodotWorldspawnLayer();
	void set_worldspawn_name(String _name); String get_worldspawn_name();
	void set_texture(String _texture); String get_texture();
	void set_node_class(String _node_class); String get_node_class();
	void set_build_visuals(bool _build_visuals); bool get_build_visuals();
	void set_collision_shape_type(QodotFGDSolidClass::CollisionShapeType _collision_shape_type); QodotFGDSolidClass::CollisionShapeType get_collision_shape_type();
	void set_script_class(Ref<Script> _script_class); Ref<Script> get_script_class();
};

#endif // !QODOT_RESOURCES_H
