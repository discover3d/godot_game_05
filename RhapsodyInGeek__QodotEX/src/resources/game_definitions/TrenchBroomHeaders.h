#ifndef TRENCHBROOM_HEADERS_H
#define TRENCHBROOM_HEADERS_H

#include <godot_cpp/classes/texture2d.hpp>

class TrenchBroomFaceAttrib : public Resource
{
	GDCLASS(TrenchBroomFaceAttrib, Resource)
private:
	String attrib_name, attrib_description;
	static void _bind_methods();
public:
	TrenchBroomFaceAttrib();
	~TrenchBroomFaceAttrib();
	void set_attrib_name(String _attrib_name); String get_attrib_name();
	void set_attrib_description(String _attrib_description); String get_attrib_description();
};


class TrenchBroomFaceAttribDefaults : public Resource
{
	GDCLASS(TrenchBroomFaceAttribDefaults, Resource)
private:
	String texture_name;
	Vector2 offset;
	Vector2 scale = Vector2(1.0f, 1.0f);
	float rotation;
	PackedStringArray surface_contents;
	PackedStringArray surface_flags;
	float surface_value;
	Color color;
	
	static void _bind_methods();
public:
	TrenchBroomFaceAttribDefaults();
	~TrenchBroomFaceAttribDefaults();

	void set_texture_name(String _texture_name); String get_texture_name();
	void set_offset(Vector2 _offset); Vector2 get_offset();
	void set_scale(Vector2 _scale); Vector2 get_scale();
	void set_rotation(float _rotation); float get_rotation();
	void set_surface_contents(PackedStringArray _surface_contents); PackedStringArray get_surface_contents();
	void set_surface_flags(PackedStringArray _surface_flags); PackedStringArray get_surface_flags();
	void set_surface_value(float _surface_value); float get_surface_value();
	void set_color(Color _color); Color get_color();

	String _to_string();
};


class TrenchBroomTag : public Resource
{
	GDCLASS(TrenchBroomTag, Resource)
public:
	enum TagMatchType {
		TEXTURE, // Tag applies to any face with a texture matching the texture name.
		CONTENT_FLAG, // Tag applies to any brush with a content flag matching the tag pattern.
		SURFACE_FLAG, // Tag applies to any face with a surface flag matching the tag pattern.
		SURFACE_PARAM, // Tag applies to any face with a special surface param.See Trenchbroom Manual for more info : https://trenchbroom.github.io/manual/latest/#special_brush_face_types
		CLASSNAME // Tag applies to any brush entity with a class name matching the tag pattern.
	};
private:
	// Name to define this tag. Not used as the matching pattern.
	String tag_name;
	
	// The attributes applied to matching faces or brushes. Only "_transparent" is
	// supported in TrenchBroom, which makes matching faces or brushes transparent.
	TypedArray<String> tag_attributes = {String("_transparent")};

	// Determines how the tag is matched. See TagMatchType.
	TagMatchType tag_match_type;

	// A string that filters which flag, param, or classname to use.
	// * can be used as a wildcard to include multiple options.
	// Example: trigger_* with TagMatchType Classname will apply
	// this tag to all brush entities with the trigger_ prefix.
	String tag_pattern;

	// A string that filters which textures recieve these attributes.
	// Only used with TagMatchType of Texture.
	String texture_name;

	static void _bind_methods();
public:
	TrenchBroomTag();
	~TrenchBroomTag();
	void set_tag_name(String _tag_name); String get_tag_name();
	void set_tag_attributes(TypedArray<String> _tag_attributes); TypedArray<String> get_tag_attributes();
	void set_tag_match_type(TagMatchType _tag_match_type); TagMatchType get_tag_match_type();
	void set_tag_pattern(String _tag_pattern); String get_tag_pattern();
	void set_texture_name(String _texture_name); String get_texture_name();
};


class TrenchBroomGameConfig : public Resource
{
	GDCLASS(TrenchBroomGameConfig, Resource)
private:
	bool export_file = false;
	String trenchbroom_games_folder;
	String game_name = String("Qodot");
	Ref<Texture2D> game_icon;
	TypedArray<Resource> fgd_files;

	// Editor Hint Tags
	TypedArray<TrenchBroomTag> brush_tags = TypedArray<TrenchBroomTag>();
	TypedArray<TrenchBroomTag> face_tags = TypedArray<TrenchBroomTag>();

	// Quake 2 Compatibility
	TypedArray<TrenchBroomFaceAttrib> face_attrib_surface_flags = TypedArray<TrenchBroomFaceAttrib>();
	TypedArray<TrenchBroomFaceAttrib> face_attrib_content_flags = TypedArray<TrenchBroomFaceAttrib>();

	TypedArray<String> _fgd_filenames = TypedArray<String>(); // Private variable for storing fgd names, used in build_class_text()

	// Private default .cfg contents
	// See also: https://trenchbroom.github.io/manual/latest/#game_configuration_files
	String _base_text = String("{"
		"	\"version\": 4,"
		"	\"name\" : \"%s\","
		"	\"icon\" : \"Icon.png\","
		"	\"fileformats\" : ["
		"		{ \"format\": \"Standard\", \"initialmap\" : \"initial_standard.map\" },"
		"		{ \"format\": \"Valve\", \"initialmap\" : \"initial_valve.map\" },"
		"		{ \"format\": \"Quake2\", \"initialmap\" : \"initial_quake2.map\" },"
		"		{ \"format\": \"Quake3\" },"
		"		{ \"format\": \"Quake3 (legacy)\" },"
		"		{ \"format\": \"Hexen2\" },"
		"		{ \"format\": \"Daikatana\" }"
		"	],"
		"	\"filesystem\": {"
		"		\"searchpath\": \".\","
		"		\"packageformat\" : { \"extension\": \"pak\", \"format\" : \"idpak\" }"
		"	},"
		"	\"textures\" : {"
		"		\"package\": { \"type\": \"directory\", \"root\" : \"textures\" },"
		"		\"format\" : { \"extensions\": [\"bmp\", \"exr\", \"hdr\", \"jpeg\", \"jpg\", \"png\", \"tga\", \"webp\"] , \"format\" : \"image\" },"
		"		\"attribute\" : \"_tb_textures\""
		"	},"
		"	\"entities\" : {"
		"		\"definitions\": [% s] ,"
		"		\"defaultcolor\" : \"0.6 0.6 0.6 1.0\","
		"		\"modelformats\" : [\"mdl\", \"md2\", \"md3\", \"bsp\", \"dkm\"]"
		"	},"
		"	\"tags\" : {"
		"		\"brush\": ["
		"			%s"
		"		],"
		"		\"brushface\" : ["
		"			%s"
		"		]"
		"	},"
		"	\"faceattribs\": {"
		"		\"surfaceflags\": ["
		"			%s"
		"		],"
		"		\"contentflags\" : ["
		"			%s"
		"		]"
		"	}"
		"}");

	static void _bind_methods();
public:
	TrenchBroomGameConfig();
	~TrenchBroomGameConfig();

	void set_export_file(bool _export_file); bool get_export_file();
	void set_trenchbroom_games_folder(String _trenchbroom_games_folder); String get_trenchbroom_games_folder();
	void set_game_name(String _game_name); String get_game_name();
	void set_game_icon(Ref<Texture2D> _game_icon); Ref<Texture2D> get_game_icon();
	void set_fgd_files(TypedArray<QodotFGDFile> _fgd_files); TypedArray<QodotFGDFile> get_fgd_files();
	void set_brush_tags(TypedArray<TrenchBroomTag> _brush_tags); TypedArray<TrenchBroomTag> get_brush_tags();
	void set_face_tags(TypedArray<TrenchBroomTag> _face_tags); TypedArray<TrenchBroomTag> get_face_tags();
	void set_face_attrib_surface_flags(TypedArray<Resource> _face_attrib_surface_flags); TypedArray<Resource> get_face_attrib_surface_flags();
	void set_face_attrib_content_flags(TypedArray<Resource> _face_attrib_content_flags); TypedArray<Resource> get_face_attrib_content_flags();

	static String get_match_key(int tag_match_type);
	String build_class_text();
	String parse_tags(TypedArray<TrenchBroomTag> tags);
	String parse_flags(TypedArray<TrenchBroomFaceAttrib> flags);
	void do_export_file();
};

#endif // !TRENCHBROOM_HEADERS_H