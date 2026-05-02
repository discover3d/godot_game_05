#ifndef QODOT_PLUGIN_H
#define QODOT_PLUGIN_H

#include <godot_cpp/classes/editor_plugin.hpp>
#include <godot_cpp/classes/weak_ref.hpp>

class QodotPlugin : public EditorPlugin
{
	GDCLASS(QodotPlugin, EditorPlugin)
private:
	Ref<QuakeMapImportPlugin> map_import_plugin = nullptr;
	Ref<QuakePaletteImportPlugin> palette_import_plugin = nullptr;
	Ref<QuakeWadImportPlugin> wad_import_plugin = nullptr;

	Control* qodot_map_control = nullptr;
	Control* qodot_map_progress_bar = nullptr;
	Ref<WeakRef> edited_object_ref = Ref<WeakRef>(nullptr);

	static void _bind_methods();
public:
	QodotPlugin();
	~QodotPlugin();

	// Editor Plugin overrides
	String _get_plugin_name() const;
	bool _handles(Object* object) const;
	void _edit(Object* object);
	void _make_visible(bool visible);
	void _enter_tree();
	void _exit_tree();

	// QodotPlugin
	void setup_project_settings();
	void try_add_project_setting(String name, int type, Variant value, Dictionary info = Dictionary());
	void add_project_setting(String name, int type, Variant value, Dictionary info = Dictionary());
	Control* create_qodot_map_control();
	Control* create_qodot_map_progress_bar();
	void qodot_map_quick_build();
	void qodot_map_full_build();
	void qodot_map_unwrap_uv2();
	void set_qodot_map_control_disabled(bool disabled);
	void qodot_map_build_progress(String step, float progress);
	void qodot_map_build_complete(QodotMap* qodot_map);
};

#endif // !QODOT_PLUGIN_H
