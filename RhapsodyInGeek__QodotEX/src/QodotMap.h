#ifndef QODOT_MAP_H
#define QODOT_MAP_H

#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/node3d.hpp>

/*
QODOT MAP

Builds Godot scenes from .map files.

A QodotMap node lets you define the source file for a map, as well as specify
the definitions for entities, textures, and materials that appear in the map.
To use this node, select an instance of the node in the Godot editor and
select "Quick Build", "Full Build", or "Unwrap UV2" from the toolbar.
Alternatively, call manual_build() from code.

@tutorial: https://qodotplugin.github.io/docs/beginner's-guide-to-qodot/
*/

class QodotMap : public Node3D
{
	GDCLASS(QodotMap, Node3D)
private:
	const bool DEBUG = false;
	const float YIELD_DURATION = 0.0f;
	// const String YIELD_SIGNAL = String("timeout");

	// Map
	String map_file = "";
	float inverse_scale_factor = 32.0f;

	// Entities
	Ref<QodotFGDFile> entity_fgd;

	// Textures
	String base_texture_dir = "res://textures";
	PackedStringArray texture_file_extensions = PackedStringArray();
	TypedArray<QodotWorldspawnLayer> worldspawn_layers;
	String brush_clip_texture = "special/clip";
	String face_skip_texture = "special/skip";
	TypedArray<QuakeWadFile> texture_wads;

	// Materials
	String material_file_extension = "tres";
	bool unshaded = false;
	Ref<Material> default_material;
	String default_material_albedo_uniform = "";

	// UV Unwrap
	float uv_unwrap_texel_size = 1.0f;

	// Build
	bool print_profiling_data = false;
	bool use_trenchbroom_group_hierarchy = false;
	bool block_until_complete = false;
	// int tree_attach_batch_size = 0;
	int set_owner_batch_size = 1000;

	// Build context variables
	Ref<Qodot> qodot;

	Dictionary profile_timestamps = Dictionary();

	Array add_child_array = Array();
	Array set_owner_array = Array();

	bool should_add_children = true;
	bool should_set_owners = true;

	Array texture_list = Array();
	QodotTextureLoader texture_loader;
	Dictionary texture_dict = Dictionary();
	TypedArray<Dictionary> texture_size_dict = TypedArray<Dictionary>();
	Dictionary material_dict = Dictionary();
	Dictionary entity_definitions = Dictionary();
	TypedArray<Dictionary> entity_dicts = TypedArray<Dictionary>();
	TypedArray<Dictionary> worldspawn_layer_dicts = TypedArray<Dictionary>();
	Dictionary entity_mesh_dict = Dictionary();
	Dictionary worldspawn_layer_mesh_dict = Dictionary();
	Array entity_nodes = Array();
	Array worldspawn_layer_nodes = Array();
	Dictionary entity_mesh_instances = Dictionary();
	Dictionary worldspawn_layer_mesh_instances = Dictionary();
	Array entity_collision_shapes = Array();
	Array worldspawn_layer_collision_shapes = Array();

	int build_step_index = 0;
	int build_step_count = 0;
	Array build_steps = Array();
	Array post_attach_steps = Array();

	static void _bind_methods();
public:
	QodotMap();
	~QodotMap();

	// Set Get
	void set_map_file(String map_file_path); String get_map_file();
	void set_inverse_scale_factor(float _inverse_scale_factor); float get_inverse_scale_factor();
	void set_entity_fgd(Ref<QodotFGDFile> entity_fgd); Ref<QodotFGDFile> get_entity_fgd();
	void set_base_texture_dir(String _base_texture_dir); String get_base_texture_dir();
	void set_texture_file_extensions(PackedStringArray _texture_file_extensions); PackedStringArray get_texture_file_extensions();
	void set_worldspawn_layers(TypedArray<QodotWorldspawnLayer> _worldspawn_layers); TypedArray<QodotWorldspawnLayer> get_worldspawn_layers();
	void set_brush_clip_texture(String _brush_clip_texture); String get_brush_clip_texture();
	void set_face_skip_texture(String _face_skip_texture); String get_face_skip_texture();
	void set_texture_wads(TypedArray<QuakeWadFile> _texture_wads); TypedArray<QuakeWadFile> get_texture_wads();
	void set_material_file_extension(String _material_file_extension); String get_material_file_extension();
	void set_unshaded(bool is_unshaded); bool get_unshaded();
	void set_default_material(Ref<Material> default_material); Ref<Material> get_default_material();
	void set_default_material_albedo_uniform(String _default_material_albedo_uniform); String get_default_material_albedo_uniform();
	void set_uv_unwrap_texel_size(float _uv_unwrap_texel_size); float get_uv_unwrap_texel_size();
	void set_print_profiling_data(bool _print_profiling_data); bool get_print_profiling_data();
	void set_use_trenchbroom_group_hierarchy(bool _use_trenchbroom_group_hierarchy); bool get_use_trenchbroom_group_hierarchy();
	void set_block_until_complete(bool _block_until_complete); bool get_block_until_complete();
	void set_owner_batch_size(int _owner_batch_size); int get_owner_batch_size();

	void _ready();

	// Utility
	void verify_and_build();
	void manual_build();
	bool verify_parameters();
	void reset_build_context();
	void start_profile(String item_name);
	void stop_profile(String item_name);
	Variant run_build_step(String step_name, Array param = Array(), String func_name = String(""));
	void add_child_editor(Node* parent, Node* node, Node* below = nullptr);
	void set_owner_editor(Node* node);

	// Build steps
	void register_build_step(String build_step, Array arguments = Array(), String target = "", bool post_attach = false);
	void run_build_steps(bool post_attach = false);
	void register_build_steps();
	void register_post_attach_steps();
	void build_map();
	void unwrap_uv2(Node* node = nullptr);
	void remove_children();
	void load_map();
	Array fetch_texture_list();
	QodotTextureLoader init_texture_loader();
	Dictionary load_textures();
	Dictionary build_materials();
	Dictionary fetch_entity_definitions();	
	void set_qodot_entity_definitions();
	void set_qodot_worldspawn_layers();
	void generate_geometry();
	TypedArray<Dictionary> fetch_entity_dicts();
	TypedArray<Dictionary> fetch_worldspawn_layer_dicts();
	Dictionary build_texture_size_dict();
	Dictionary build_libmap_entity_definitions(Dictionary entity_definitions);
	Array build_libmap_worldspawn_layers(Array worldspawn_layers);
	Array build_entity_nodes();
	Array build_worldspawn_layer_nodes();
	void resolve_group_hierarchy();
	Node* get_node_by_tb_id(String target_id, Dictionary entity_nodes);
	Array build_entity_collision_shape_nodes();
	Array build_worldspawn_layer_collision_shape_nodes();
	void build_entity_collision_shapes();
	void build_worldspawn_layer_collision_shapes();
	Dictionary build_entity_mesh_dict();
	Dictionary build_worldspawn_layer_mesh_dict();
	Dictionary build_entity_mesh_instances();
	Dictionary build_worldspawn_layer_mesh_instances();
	void apply_entity_meshes();
	void apply_worldspawn_layer_meshes();
	void queue_add_child(Node* parent, Node* node, Node* below = nullptr, bool relative = false);
	void add_children();
	void add_children_complete();
	void set_owners();
	void set_owners_complete();
	void apply_properties();
	void connect_signals();
	void connect_signal(Node* entity_node, Node* target_node);
	void remove_transient_nodes();
	Array get_nodes_by_targetname(String targetname);
	void _build_complete();
};

#endif // !QODOT_MAP_H
