#include "../core/Qodot.h"

QuakeMapImportPlugin::QuakeMapImportPlugin() {}
QuakeMapImportPlugin::~QuakeMapImportPlugin() {}

String QuakeMapImportPlugin::_get_importer_name() const {
	return String("qodot.map");
}

String QuakeMapImportPlugin::_get_visible_name() const {
	return String("Quake Map");
}

String QuakeMapImportPlugin::_get_resource_type() const {
	return String("Resource");
}

PackedStringArray QuakeMapImportPlugin::_get_recognized_extensions() const {
	PackedStringArray arr;
	arr.append(String("map"));
	return arr;
}

double QuakeMapImportPlugin::_get_priority() const {
	return 1.0;
}

String QuakeMapImportPlugin::_get_save_extension() const {
	return String("tres");
}

TypedArray<Dictionary> QuakeMapImportPlugin::_get_import_options(const String& path, int32_t preset_index) const {
	return TypedArray<Dictionary>();
}

int32_t QuakeMapImportPlugin::_get_preset_count() const {
	return 0;
}

int32_t QuakeMapImportPlugin::_get_import_order() const {
	return 0;
}

Error QuakeMapImportPlugin::_import(const String& source_file, const String& save_path, const Dictionary& options, const TypedArray<String>& platform_variants, const TypedArray<String>& gen_files) const {
	String save_path_str = save_path + String(".") + _get_save_extension();

	Ref<QuakeMapFile> map_resource;

	Ref<QuakeMapFile> existing_resource = Ref<QuakeMapFile>(ResourceLoader::get_singleton()->load(save_path_str));
	if (!existing_resource.is_null()) {
		map_resource = existing_resource;
		map_resource->revision += 1;
	}
	else
		map_resource.instantiate();

	return ResourceSaver::get_singleton()->save(map_resource, save_path_str);
}

void QuakeMapImportPlugin::_bind_methods() {}
