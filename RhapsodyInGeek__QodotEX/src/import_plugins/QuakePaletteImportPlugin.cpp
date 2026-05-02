#include "../core/Qodot.h"
#include <godot_cpp/classes/file_access.hpp>

QuakePaletteImportPlugin::QuakePaletteImportPlugin() {}
QuakePaletteImportPlugin::~QuakePaletteImportPlugin() {}

String QuakePaletteImportPlugin::_get_importer_name() const {
	return String("qodot.palette");
}

String QuakePaletteImportPlugin::_get_visible_name() const {
	return String("Quake Palette");
}

String QuakePaletteImportPlugin::_get_resource_type() const {
	return String("Resource");
}

PackedStringArray QuakePaletteImportPlugin::_get_recognized_extensions() const {
	PackedStringArray arr;
	arr.append("lmp");
	return arr;
}

String QuakePaletteImportPlugin::_get_save_extension() const {
	return String("tres");
}

TypedArray<Dictionary> QuakePaletteImportPlugin::_get_import_options(const String& path, int32_t preset_index) const {
	return TypedArray<Dictionary>();
}

int32_t QuakePaletteImportPlugin::_get_preset_count() const {
	return 0;
}

int32_t QuakePaletteImportPlugin::_get_import_order() const {
	return 0;
}

Error QuakePaletteImportPlugin::_import(const String& source_file, const String& save_path, const Dictionary& options, const TypedArray<String>& platform_variants, const TypedArray<String>& gen_files) const {
	String save_path_str = save_path + String(".") + _get_save_extension();

	Ref<FileAccess> file;
	file = file->open(source_file, FileAccess::READ);
	if (file.is_null()) {
		Error err = FileAccess::get_open_error();
		UtilityFunctions::print(String("Error opening super.lmp file: "), err);
		return err;
	}

	PackedColorArray colors = PackedColorArray();

	while (true) {
		int red = file->get_8();
		int green = file->get_8();
		int blue = file->get_8();
		Color color = Color(red / 255.0f, green / 255.0f, blue / 255.0f);

		colors.append(color);

		if (file->eof_reached())
			break;

		if (colors.size() == 256)
			break;
	}

	Ref<QuakePaletteFile> palette_resource;
	palette_resource.instantiate();
	palette_resource->set_colors(colors);

	return ResourceSaver::get_singleton()->save(palette_resource, save_path_str);
}

void QuakePaletteImportPlugin::_bind_methods() {}