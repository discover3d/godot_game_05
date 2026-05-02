#include "../core/Qodot.h"
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/image_texture.hpp>

QuakeWadImportPlugin::QuakeWadImportPlugin() {}
QuakeWadImportPlugin::~QuakeWadImportPlugin() {}

String QuakeWadImportPlugin::_get_importer_name() const {
	return "qodot.wad";
}

String QuakeWadImportPlugin::_get_visible_name() const {
	return "Quake Texture2D WAD";
}

String QuakeWadImportPlugin::_get_resource_type() const {
	return "Resource";
}

PackedStringArray QuakeWadImportPlugin::_get_recognized_extensions() const {
	PackedStringArray arr;
	arr.append("wad");
	return arr;
}

String QuakeWadImportPlugin::_get_save_extension() const {
	return "res";
}

bool QuakeWadImportPlugin::_get_option_visibility(const String& path, const StringName& option_name, const Dictionary& options) const {
	return true;
}

TypedArray<Dictionary> QuakeWadImportPlugin::_get_import_options(const String& path, int32_t preset_index) const {
	Dictionary palette_dict = Dictionary();
	palette_dict["name"] = "palette_file";
	palette_dict["default_value"] = "res://addons/qodot/palette.lmp";
	palette_dict["property_hint"] = (int)PropertyHint::PROPERTY_HINT_FILE;
	palette_dict["hint_string"] = "*.lmp";

	Dictionary get_mips_dict = Dictionary();
	get_mips_dict["name"] = "generate_mipmaps";
	get_mips_dict["default_value"] = true;
	get_mips_dict["property_hint"] = (int)PropertyHint::PROPERTY_HINT_NONE;

	TypedArray<Dictionary> arr;
	arr.append(palette_dict);
	arr.append(get_mips_dict);
	return arr;
}

int32_t QuakeWadImportPlugin::_get_preset_count() const {
	return 0;
}

int32_t QuakeWadImportPlugin::_get_import_order() const {
	return 0;
}

double QuakeWadImportPlugin::_get_priority() const {
	return 1.0f;
}

Error QuakeWadImportPlugin::_import(const String& source_file, const String& save_path, const Dictionary& options, const TypedArray<String>& platform_variants, const TypedArray<String>& gen_files) const {
	ResourceLoader* LOADER = ResourceLoader::get_singleton();
	String save_path_str = save_path + String(".") + _get_save_extension();

	Ref<FileAccess> file;
	file = file->open(source_file, FileAccess::ModeFlags::READ);
	if (file.is_null()) {
		Error err = file->get_open_error();
		UtilityFunctions::printerr("Error opening WAD file: " + String::num((int64_t)err));
		return err;
	}

	String palette_path = (String)options["palette_file"];
	Ref<Resource> palette_file = LOADER->load(palette_path);
	if (palette_file.is_null()) {
		UtilityFunctions::printerr("Invalid palette file");
		return Error::ERR_CANT_ACQUIRE_RESOURCE;
	}

	String magic_str = file->get_buffer(4).get_string_from_ascii();
	if (magic_str != "WAD2") {
		UtilityFunctions::printerr("Invalid WAD magic");
		return Error::ERR_INVALID_DATA;
	}

	uint32_t num_entries = file->get_32();
	uint32_t dir_offset = file->get_32();

	file->seek(0);
	file->seek(dir_offset);

	List<WadEntry> entries = List<WadEntry>();
	for (int i = 0; i < num_entries; i++) {
		WadEntry entry = WadEntry();
		entry.offset = file->get_32();
		entry.in_wad_size = file->get_32();
		entry.size = file->get_32();
		entry.type = file->get_8();
		entry.compression = file->get_8();
		entry.unknown = file->get_16();
		entry.name_str = file->get_buffer(TEXTURE_NAME_LENGTH).get_string_from_ascii();

		if (entry.type == (uint8_t)WadEntryType::MipsTexture)
			entries.push_back(entry);
	}

	std::vector<TextureData> texture_data_array;
	texture_data_array.resize(entries.size());
	for (int i = 0; i < entries.size(); i++) {
		file->seek(0);
		file->seek(entries[i].offset);

		String name_str = file->get_buffer(TEXTURE_NAME_LENGTH).get_string_from_ascii();
		uint32_t width = file->get_32();
		uint32_t height = file->get_32();

		std::vector<uint32_t> mip_offsets;
		mip_offsets.resize(MAX_MIP_LEVELS);
		for (int j = 0; j < MAX_MIP_LEVELS; j++) {
			mip_offsets[j] = file->get_32();
		}

		texture_data_array[i] = TextureData(name_str, width, height, file->get_buffer(width * height));
	}

	Dictionary textures = Dictionary();
	PackedColorArray colors = palette_file->get("colors");
	for (int i = 0; i < texture_data_array.size(); i++) {
		TextureData& tex = texture_data_array[i];

		PackedByteArray pixels_rgb;
		pixels_rgb.resize(tex.pixel_data.size() * 3);
		for (int j = 0; j < tex.pixel_data.size(); j++) {
			Color rgb_color = colors[tex.pixel_data[j]];
			pixels_rgb[(j * 3)] = (uint8_t)rgb_color.get_r8();
			pixels_rgb[(j * 3) + 1] = (uint8_t)rgb_color.get_g8();
			pixels_rgb[(j * 3) + 2] = (uint8_t)rgb_color.get_b8();
		}

		Ref<Image> texture_image = Image::create_from_data((int)tex.width, (int)tex.height, false, Image::Format::FORMAT_RGB8, pixels_rgb);
		if ((bool)options["generate_mipmaps"])
			texture_image->generate_mipmaps();

		Ref<ImageTexture> texture = ImageTexture::create_from_image(texture_image);

		textures[tex.name] = texture;
	}

	Ref<QuakeWadFile> wad_resource;
	wad_resource.instantiate();
	wad_resource->set_textures(textures);
	return ResourceSaver::get_singleton()->save(wad_resource, save_path_str);
}

void QuakeWadImportPlugin::_bind_methods() {};