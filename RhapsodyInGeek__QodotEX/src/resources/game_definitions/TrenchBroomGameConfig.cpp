#include "../../core/Qodot.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/dir_access.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/image.hpp>

TrenchBroomGameConfig::TrenchBroomGameConfig() {
	if (game_icon.is_null())
		if (ResourceLoader::get_singleton()->exists("res://addons/qodot/icon.png"))
			game_icon = Ref<Texture2D>(ResourceLoader::get_singleton()->load("res://addons/qodot/icon.png"));
}

TrenchBroomGameConfig::~TrenchBroomGameConfig() {}

// Exports or updates a folder in the /games directory, with an icon, .cfg, and all accompanying FGDs
void TrenchBroomGameConfig::set_export_file(bool _export_file) {
	if (_export_file != export_file)
		if (Engine::get_singleton()->is_editor_hint())
			do_export_file();
}

bool TrenchBroomGameConfig::get_export_file() { return export_file; }
void TrenchBroomGameConfig::set_trenchbroom_games_folder(String _trenchbroom_games_folder) { trenchbroom_games_folder = _trenchbroom_games_folder; }
String TrenchBroomGameConfig::get_trenchbroom_games_folder() { return trenchbroom_games_folder; }
void TrenchBroomGameConfig::set_game_name(String _game_name) { game_name = _game_name; }
String TrenchBroomGameConfig::get_game_name() { return game_name; }
void TrenchBroomGameConfig::set_game_icon(Ref<Texture2D> _game_icon) { game_icon = _game_icon; }
Ref<Texture2D> TrenchBroomGameConfig::get_game_icon() { return game_icon; }
void TrenchBroomGameConfig::set_fgd_files(TypedArray<QodotFGDFile> _fgd_files) { fgd_files = _fgd_files; }
TypedArray<QodotFGDFile> TrenchBroomGameConfig::get_fgd_files() { return fgd_files; }
void TrenchBroomGameConfig::set_brush_tags(TypedArray<TrenchBroomTag> _brush_tags) { brush_tags = _brush_tags; }
TypedArray<TrenchBroomTag> TrenchBroomGameConfig::get_brush_tags() { return brush_tags; }
void TrenchBroomGameConfig::set_face_tags(TypedArray<TrenchBroomTag> _face_tags) { face_tags = _face_tags; }
TypedArray<TrenchBroomTag> TrenchBroomGameConfig::get_face_tags() { return face_tags; }
void TrenchBroomGameConfig::set_face_attrib_surface_flags(TypedArray<Resource> _face_attrib_surface_flags) { face_attrib_surface_flags = _face_attrib_surface_flags; }
TypedArray<Resource> TrenchBroomGameConfig::get_face_attrib_surface_flags() { return face_attrib_surface_flags; }
void TrenchBroomGameConfig::set_face_attrib_content_flags(TypedArray<Resource> _face_attrib_content_flags) { face_attrib_content_flags = _face_attrib_content_flags; }
TypedArray<Resource> TrenchBroomGameConfig::get_face_attrib_content_flags() { return face_attrib_content_flags; }

// Matches tag key enum to the String name used in .cfg
String TrenchBroomGameConfig::get_match_key(int tag_match_type) {
	Dictionary tag_keys = Dictionary();
	tag_keys[0] = "texture";
	tag_keys[1] = "content_flag";
	tag_keys[2] = "surface_flag";
	tag_keys[3] = "surface_parm";
	tag_keys[4] = "classname";
	return tag_keys[tag_match_type];
}

// Generates completed text for a .cfg file
String TrenchBroomGameConfig::build_class_text() {
	String fgd_filename_str = "";
	for (int i = 0; i < _fgd_filenames.size(); i++) {
		fgd_filename_str += "\"" + String(_fgd_filenames[i]) + "\"";
		if (i < _fgd_filenames.size() - 1)
			fgd_filename_str += ", ";
	}
	Array tags_arr = Array();
	tags_arr.append(parse_tags(brush_tags));
	tags_arr.append(parse_tags(face_tags));
	tags_arr.append(parse_flags(face_attrib_surface_flags));
	tags_arr.append(parse_flags(face_attrib_content_flags));

	_base_text.format(tags_arr);
	return _base_text;
}

// Converts brush, face, and attribute tags into a .cfg-usable String
String TrenchBroomGameConfig::parse_tags(TypedArray<TrenchBroomTag> tags) {
	String tags_str = "";
	for (int i = 0; i < tags.size(); i++) {
		Ref<TrenchBroomTag> brush_tag = tags[i];
		tags_str += "{\n";
		tags_str += "\t\t\t\t\"name\": \"" + brush_tag->get_tag_name() + "\",\n";
		String attribs_str = "";
		for (int a = 0; a < brush_tag->get_tag_attributes().size(); a++) {
			attribs_str += "\"" + String(brush_tag->get_tag_attributes()[a]) + "\"";
			if (a < brush_tag->get_tag_attributes().size() - 1)
				attribs_str += ", ";			
		}
		tags_str += "\t\t\t\t\"attribs\": [ " + attribs_str + " ],\n";
		tags_str += "\t\t\t\t\"match\": \"" + get_match_key(brush_tag->get_tag_match_type()) + "\",\n";
		tags_str += "\t\t\t\t\"pattern\": \"" + brush_tag->get_tag_pattern() + "\"";
		if (brush_tag->get_texture_name() != "")
			tags_str += ",\n\t\t\t\t\"texture\": \"" + brush_tag->get_texture_name() + "\"";
		tags_str += "\n\t\t\t}";
		if (i < tags.size() - 1)
			tags_str += ",";
	}
	return tags_str;
}

// Converts array of flags to .cfg String
String TrenchBroomGameConfig::parse_flags(TypedArray<TrenchBroomFaceAttrib> flags) {
	String flags_str = "";
	for (int i = 0; i < flags.size(); i++) {
		Ref<TrenchBroomFaceAttrib> attrib_flag = flags[i];
		flags_str += "{\n\t\t\t\t\"name\": \"" + attrib_flag->get_attrib_name() + "\",\n";
		flags_str += "\t\t\t\t\"description\": \"" + attrib_flag->get_attrib_description() + "\"\n";
		flags_str += "\t\t\t)";
		if (i < flags.size() - 1)
			flags_str += ",";
	}
	return flags_str;
}

// Exports or updates a folder in the /games directory, with an icon, .cfg, and all accompanying FGDs
void TrenchBroomGameConfig::do_export_file() {
	if (trenchbroom_games_folder.is_empty()) {
		UtilityFunctions::print("Skipping export: No TrenchBroom games folder defined");
		return;
	}

	String config_folder = trenchbroom_games_folder + "/" + game_name;
	Ref<DirAccess> config_dir;
	config_dir = config_dir->open(config_folder);
	if (config_dir.is_null()) {
		UtilityFunctions::print("Couldn't open directory, creating...");
		Error err = DirAccess::make_dir_recursive_absolute(config_folder);
		if (err != Error::OK) {
			UtilityFunctions::print("Skipping export: Failed to create directory");
			return;
		}
		config_dir = DirAccess::open(config_folder);
	}
	if (fgd_files.size() == 0) {
		UtilityFunctions::print("Skipping export: No FGD files");
		return;
	}
	UtilityFunctions::print("Exporting TrenchBroom Game Config Folder to ", config_folder);

	// Game Icon
	String game_icon_path = config_folder + "/icon.png";
	UtilityFunctions::print("Exporting game icon to ", game_icon_path);
	Ref<Image> export_icon = game_icon->get_image();
	export_icon->resize(32, 32, Image::INTERPOLATE_LANCZOS);
	export_icon->save_png(game_icon_path);

	// .cfg
	Dictionary export_config_file = {};
	export_config_file["game_name"] = game_name;
	_fgd_filenames = TypedArray<String>();
	for (int i = 0; i < fgd_files.size(); i++) {
		Ref<QodotFGDFile> fgd_file = fgd_files[i];
		_fgd_filenames.append(fgd_file->get_fgd_name() + ".fgd");
	}
	export_config_file["target_file"] = config_folder + "/GameConfig.cfg";
	UtilityFunctions::print("Exporting TrenchBroom Game Config File to ", export_config_file["target_file"]);
	Ref<FileAccess> file;
	file = file->open(export_config_file["target_file"], FileAccess::WRITE);
	file->store_string(build_class_text());
	file->close();

	// FGDs
	for (int i = 0; i < fgd_files.size(); i++) {
		Ref<QodotFGDFile> export_fgd = Ref<QodotFGDFile>(fgd_files[i])->duplicate();
		export_fgd->set_target_folder(config_folder);
		export_fgd->do_export_file();
	}

	UtilityFunctions::print("Export complete\n");
}

void TrenchBroomGameConfig::_bind_methods() {
	ADD_GROUP("Game Configuration", "");

	ClassDB::bind_method(D_METHOD("set_export_file", "export_file"), &TrenchBroomGameConfig::set_export_file);
	ClassDB::bind_method(D_METHOD("get_export_file"), &TrenchBroomGameConfig::get_export_file);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "export_file"), "set_export_file", "get_export_file");

	ClassDB::bind_method(D_METHOD("set_trenchbroom_games_folder", "trenchbroom_games_folder"), &TrenchBroomGameConfig::set_trenchbroom_games_folder);
	ClassDB::bind_method(D_METHOD("get_trenchbroom_games_folder"), &TrenchBroomGameConfig::get_trenchbroom_games_folder);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "trenchbroom_games_folder", PROPERTY_HINT_GLOBAL_DIR), "set_trenchbroom_games_folder", "get_trenchbroom_games_folder");

	ClassDB::bind_method(D_METHOD("set_game_name", "game_name"), &TrenchBroomGameConfig::set_game_name);
	ClassDB::bind_method(D_METHOD("get_game_name"), &TrenchBroomGameConfig::get_game_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "game_name"), "set_game_name", "get_game_name");

	ClassDB::bind_method(D_METHOD("set_game_icon", "game_icon"), &TrenchBroomGameConfig::set_game_icon);
	ClassDB::bind_method(D_METHOD("get_game_icon"), &TrenchBroomGameConfig::get_game_icon);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "game_icon"), "set_game_icon", "get_game_icon");

	ADD_GROUP("Hint Tags", "");

	ClassDB::bind_method(D_METHOD("set_brush_tags", "brush_tags"), &TrenchBroomGameConfig::set_brush_tags);
	ClassDB::bind_method(D_METHOD("get_brush_tags"), &TrenchBroomGameConfig::get_brush_tags);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "brush_tags", PROPERTY_HINT_ARRAY_TYPE, "TrenchBroomTag"), "set_brush_tags", "get_brush_tags");

	ClassDB::bind_method(D_METHOD("set_face_tags", "face_tags"), &TrenchBroomGameConfig::set_face_tags);
	ClassDB::bind_method(D_METHOD("get_face_tags"), &TrenchBroomGameConfig::get_face_tags);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "face_tags", PROPERTY_HINT_ARRAY_TYPE, "TrenchBroomTag"), "set_face_tags", "get_face_tags");

	ADD_GROUP("Face Attributes", "");

	ClassDB::bind_method(D_METHOD("set_face_attrib_surface_flags", "face_attrib_surface_flags"), &TrenchBroomGameConfig::set_face_attrib_surface_flags);
	ClassDB::bind_method(D_METHOD("get_face_attrib_surface_flags"), &TrenchBroomGameConfig::get_face_attrib_surface_flags);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "face_attrib_surface_flags", PROPERTY_HINT_ARRAY_TYPE, "TrenchBroomFaceAttrib"), "set_face_attrib_surface_flags", "get_face_attrib_surface_flags");

	ClassDB::bind_method(D_METHOD("set_face_attrib_content_flags", "face_attrib_content_flags"), &TrenchBroomGameConfig::set_face_attrib_content_flags);
	ClassDB::bind_method(D_METHOD("get_face_attrib_content_flags"), &TrenchBroomGameConfig::get_face_attrib_content_flags);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "face_attrib_content_flags", PROPERTY_HINT_ARRAY_TYPE, "TrenchBroomFaceAttrib"), "set_face_attrib_content_flags", "get_face_attrib_content_flags");
}