#ifndef QODOT_UTILS_H
#define QODOT_UTILS_H

#include <unordered_map>
#include <godot_cpp/classes/standard_material3d.hpp>

// General purpose utility functions namespaced to Qodot for compatibility
class QodotUtil : public RefCounted
{
	GDCLASS(QodotUtil, RefCounted)
private:
	static void _bind_methods();
public:
	// Print debug messages. True to print, false to ignore.
	const bool DEBUG = true;

	QodotUtil();
	~QodotUtil();

	// Const-predicated print function to avoid excess log spam
	// Print msg if DEBUG is true
	static void debug_print(String msg);

	// Return a string that corresponds to the current OS's newline control character(s)
	static String newline();

	// Create a dictionary suitable for creating a category with name when overriding Object._get_property_list
	static Dictionary category_dict(String name);

	// Create a dictionary suitable for overriding Object._get_property_list with
	// Creates a property with name and type from GlobalScope::Variant::Type
	// Optionally, provide hint from GlobalScope::PropertyHint and corresponding hint_string, and usage from GlobalScope::PropertyUsageFlags
	static Dictionary property_dict(String name, int type, int hint = -1, String hint_string = String(""), int usage = -1);

	static bool has_csharp_support();
};


class QodotTextureLoader : public RefCounted
{
	GDCLASS(QodotTextureLoader, RefCounted)
private:
	// Parameters
	String base_texture_path;
	PackedStringArray texture_extensions;
	Array texture_wads;

	// Instances
	TypedArray<Resource> texture_wad_resources = TypedArray<Resource>();
	bool unshaded = false;

	static void _bind_methods();
public:
	// TrenchBroom empty texture string
	const String TEXTURE_EMPTY = "__TB_empty";

	enum PBRSuffix {
		NORMAL,
		METALLIC,
		ROUGHNESS,
		EMISSION,
		AO,
		HEIGHT
	};

	// Suffix string / Godot enum / StandardMaterial3D property
	const std::unordered_map<PBRSuffix, String> PBR_SUFFIX_NAMES = {
		{PBRSuffix::NORMAL, String("normal")},
		{PBRSuffix::METALLIC, String("metallic")},
		{PBRSuffix::ROUGHNESS, String("roughness")},
		{PBRSuffix::EMISSION, String("emission")},
		{PBRSuffix::AO, String("ao")},
		{PBRSuffix::HEIGHT, String("height")}
	};

	const std::unordered_map<PBRSuffix, String> PBR_SUFFIX_PATTERNS = {
		{PBRSuffix::NORMAL, String("%s_normal.%s")},
		{PBRSuffix::METALLIC, String("%s_metallic.%s")},
		{PBRSuffix::ROUGHNESS, String("%s_roughness.%s")},
		{PBRSuffix::EMISSION, String("%s_emission.%s")},
		{PBRSuffix::AO, String("%s_ao.%s")},
		{PBRSuffix::HEIGHT, String("%s_height.%s")}
	};

	const std::unordered_map<PBRSuffix, StandardMaterial3D::TextureParam> PBR_SUFFIX_TEXTURES = {
		{PBRSuffix::NORMAL, StandardMaterial3D::TextureParam::TEXTURE_NORMAL},
		{PBRSuffix::METALLIC, StandardMaterial3D::TextureParam::TEXTURE_METALLIC},
		{PBRSuffix::ROUGHNESS, StandardMaterial3D::TextureParam::TEXTURE_ROUGHNESS},
		{PBRSuffix::EMISSION, StandardMaterial3D::TextureParam::TEXTURE_EMISSION},
		{PBRSuffix::AO, StandardMaterial3D::TextureParam::TEXTURE_AMBIENT_OCCLUSION},
		{PBRSuffix::HEIGHT, StandardMaterial3D::TextureParam::TEXTURE_HEIGHTMAP}
	};

	const std::unordered_map<PBRSuffix, String> PBR_SUFFIX_PROPERTIES = {
		{PBRSuffix::NORMAL, String("normal_enabled")},
		{PBRSuffix::EMISSION, String("emission_enabled")},
		{PBRSuffix::AO, String("ao_enabled")},
		{PBRSuffix::HEIGHT, String("heightmap_enabled")}
	};

	QodotTextureLoader();
	~QodotTextureLoader();

	void set_base_texture_path(String _base_texture_path); String get_base_texture_path();
	void set_texture_extensions(PackedStringArray _texture_extensions); PackedStringArray get_texture_extensions();
	void set_texture_wads(Array _texture_wads); Array get_texture_wads();
	void set_texture_wad_resources(TypedArray<Resource> _texture_wad_resources); TypedArray<Resource> get_texture_wad_resources();
	void set_unshaded(bool is_unshaded); bool get_unshaded();

	String get_pbr_suffix_pattern(int suffix);

	// Business logic
	void load_texture_wad_resources(Array texture_wads);
	Dictionary load_textures(Array texture_list);
	Texture2D load_texture(String texture_name);
	Dictionary create_materials(Array texture_list, String material_extension, Ref<Material> default_material, String default_material_albedo_uniform);
	Ref<Material> create_material(String texture_name, String material_extension, Ref<Material> default_material, String default_albedo_uniform);

	// PBR Texture fetching
	Dictionary get_pbr_textures(String texture_name);
	Texture2D get_pbr_texture(String texture, PBRSuffix suffix);
};

#endif // !QODOT_UTILS_H
