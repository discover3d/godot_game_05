#ifndef QUAKE_IMPORT_PLUGINS_H
#define QUAKE_IMPORT_PLUGINS_H

#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/resource_saver.hpp>
#include <godot_cpp/classes/editor_import_plugin.hpp>

class QuakeMapImportPlugin : public EditorImportPlugin
{
	GDCLASS(QuakeMapImportPlugin, EditorImportPlugin)
private:
	static void _bind_methods();
public:
	QuakeMapImportPlugin();
	~QuakeMapImportPlugin();

	String _get_importer_name() const;
	String _get_visible_name() const;
	String _get_resource_type() const;
	PackedStringArray _get_recognized_extensions() const;
	double _get_priority() const;
	String _get_save_extension() const;
	TypedArray<Dictionary> _get_import_options(const String& path, int32_t preset_index) const;
	int32_t _get_preset_count() const;
	int32_t _get_import_order() const;
	Error _import(const String& source_file, const String& save_path, const Dictionary& options, const TypedArray<String>& platform_variants, const TypedArray<String>& gen_files) const;
};


class QuakePaletteImportPlugin : public EditorImportPlugin
{
	GDCLASS(QuakePaletteImportPlugin, EditorImportPlugin)
private:
	static void _bind_methods();
public:
	QuakePaletteImportPlugin();
	~QuakePaletteImportPlugin();

	String _get_importer_name() const;
	String _get_visible_name() const;
	String _get_resource_type() const;
	PackedStringArray _get_recognized_extensions() const;
	String _get_save_extension() const;
	TypedArray<Dictionary> _get_import_options(const String& path, int32_t preset_index) const;
	int32_t _get_preset_count() const;
	int32_t _get_import_order() const;
	Error _import(const String& source_file, const String& save_path, const Dictionary& options, const TypedArray<String>& platform_variants, const TypedArray<String>& gen_files) const;
};


class QuakeWadImportPlugin : public EditorImportPlugin
{
	GDCLASS(QuakeWadImportPlugin, EditorImportPlugin)
private:
	enum WadEntryType {
		Palette = 0x40,
		SBarPic = 0x42,
		MipsTexture = 0x44,
		ConsolePic = 0x45
	};

	typedef struct WadEntry {
		uint32_t offset;
		uint32_t in_wad_size;
		uint32_t size;
		uint8_t type;
		uint8_t compression;
		uint16_t unknown;
		String name_str;
	} WadEntry;

	typedef struct TextureData
	{
		String name;
		uint32_t width;
		uint32_t height;
		PackedByteArray pixel_data;

		TextureData(String _name, uint32_t _width, uint32_t _height, PackedByteArray _pixel_data) {
			name = _name;
			width = _width;
			height = _height;
			pixel_data = _pixel_data;
		}
	} TextureData;

	const int TEXTURE_NAME_LENGTH = 16;
	const int MAX_MIP_LEVELS = 4;

	static void _bind_methods();
public:
	QuakeWadImportPlugin();
	~QuakeWadImportPlugin();

	String _get_importer_name() const;
	String _get_visible_name() const;
	String _get_resource_type() const;
	PackedStringArray _get_recognized_extensions() const;
	String _get_save_extension() const;
	bool _get_option_visibility(const String& path, const StringName& option_name, const Dictionary& options) const;
	TypedArray<Dictionary> _get_import_options(const String& path, int32_t preset_index) const;
	int32_t _get_preset_count() const;
	int32_t _get_import_order() const;
	double _get_priority() const;
	Error _import(const String& source_file, const String& save_path, const Dictionary& options, const TypedArray<String>& platform_variants, const TypedArray<String>& gen_files) const;
};

#endif // !QUAKE_IMPORT_PLUGINS_H
