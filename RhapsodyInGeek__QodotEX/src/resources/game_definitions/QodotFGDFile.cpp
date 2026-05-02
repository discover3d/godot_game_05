#include "../../core/Qodot.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/file_access.hpp>

QodotFGDFile::QodotFGDFile() {}
QodotFGDFile::~QodotFGDFile() {}

void QodotFGDFile::set_export_file(bool _export_file) {
	if (_export_file != export_file)
		do_export_file();
}

bool QodotFGDFile::get_export_file() { return export_file; }

void QodotFGDFile::do_export_file() {
	if (Engine::get_singleton()->is_editor_hint() && get_fgd_classes().size() > 0) {
		if (target_folder.is_empty()) {
			UtilityFunctions::print("Skipping export: No target folder");
			return;
		}

		if (fgd_name == "")
			UtilityFunctions::print("Skipping export: Empty FGD name");

		String fgd_file = target_folder + "/" + fgd_name + ".fgd";

		UtilityFunctions::print("Exporting FGD to ", fgd_file);
		Ref<FileAccess> file;
		file = file->open(fgd_file, FileAccess::WRITE);
		file->store_string(build_class_text());
		file->close();
	}
}

void QodotFGDFile::set_target_folder(String _target_folder) { target_folder = _target_folder; }
String QodotFGDFile::get_target_folder() { return target_folder; }
void QodotFGDFile::set_fgd_name(String _fgd_name) { fgd_name = _fgd_name; }
String QodotFGDFile::get_fgd_name() { return fgd_name; }
void QodotFGDFile::set_base_fgd_files(TypedArray<QodotFGDFile> _base_fgd_files) { base_fgd_files = _base_fgd_files; }
TypedArray<QodotFGDFile> QodotFGDFile::get_base_fgd_files() { return base_fgd_files; }
void QodotFGDFile::set_entity_definitions(TypedArray<QodotFGDClass> _entity_definitions) { entity_definitions = _entity_definitions; }
TypedArray<QodotFGDClass> QodotFGDFile::get_entity_definitions() { return entity_definitions; }

String QodotFGDFile::build_class_text() {
	String res = "";

	for (int i; i < base_fgd_files.size(); i++)
		res += Ref<QodotFGDFile>(base_fgd_files[i])->build_class_text();

	TypedArray<QodotFGDClass> entities = get_fgd_classes();
	for (int i = 0; i < entities.size(); i++) {
		Ref<QodotFGDClass> ent = entities[i];
		if (ent->get_qodot_internal())
			continue;
		res += ent->build_def_text();
		if (i < entities.size() - 1)
			res += "\n";
	}

	return res;
}

TypedArray<QodotFGDClass> QodotFGDFile::get_fgd_classes() {
	TypedArray<QodotFGDClass> res = TypedArray<QodotFGDClass>();
	for (int i = 0; i < entity_definitions.size(); i++) {
		Ref<QodotFGDClass> cur_ent_def = entity_definitions[i];
		if (cur_ent_def.is_null())
			continue;
		res.append(cur_ent_def);
	}
	return res;
}

Dictionary QodotFGDFile::build_entity_definitions() {
	Dictionary res = Dictionary();

	for (int i = 0; i < base_fgd_files.size(); i++) {
		Dictionary fgd_res = Ref<QodotFGDFile>(base_fgd_files[i])->build_entity_definitions();
		Array keys = fgd_res.keys();
		for (int k = 0; k < keys.size(); k++) {
			res[keys[k]] = fgd_res[keys[k]];
		}
	}

	TypedArray<QodotFGDClass> fgd_classes = get_fgd_classes();
	for (int i = 0; i < fgd_classes.size(); i++) {
		Ref<QodotFGDClass> ent = fgd_classes[i];
		if (ent->prefix == "@PointClass" || ent->prefix == "@SolidClass") {
			Ref<QodotFGDClass> entity_def = ent->duplicate();
			Dictionary meta_properties = Dictionary();
			Dictionary class_properties = Dictionary();
			Dictionary class_property_descriptions = Dictionary();

			TypedArray<QodotFGDClass> base_class_list = _generate_base_class_list(entity_def);
			for (int b = 0; b < base_class_list.size(); b++) {
				Ref<QodotFGDClass> base_class = base_class_list[i];
				Array keys = base_class->get_meta_properties().keys();
				for (int k = 0; k < keys.size(); k++)
					meta_properties[keys[k]] = base_class->get_meta_properties()[keys[k]];

				keys = base_class->get_class_properties().keys();
				for (int k = 0; k < keys.size(); k++)
					class_properties[keys[k]] = base_class->get_class_properties()[keys[k]];

				keys = base_class->get_class_property_descriptions().keys();
				for (int k = 0; k < keys.size(); k++)
					class_property_descriptions[keys[k]] = base_class->get_class_property_descriptions()[keys[k]];

				entity_def->set_meta_properties(meta_properties);
				entity_def->set_class_properties(class_properties);
				entity_def->set_class_property_descriptions(class_property_descriptions);

				res[ent->get_classname()] = entity_def;
			}

		}
	}

	return res;
}

TypedArray<QodotFGDClass> QodotFGDFile::_generate_base_class_list(Ref<QodotFGDClass> entity_def, TypedArray<String> visited_base_classes = TypedArray<String>()) {
	TypedArray<QodotFGDClass> base_classes = TypedArray<QodotFGDClass>();

	visited_base_classes.append(entity_def->get_classname());

	// End recursive search if no more base_classes
	if (entity_def->get_base_classes().size() == 0)
		return base_classes;

	// Traverse up to the next level of hierarchy, if not already visited
	for (int i = 0; i < entity_def->get_base_classes().size(); i++) {
		Ref<QodotFGDClass> base_class = entity_def->get_base_classes()[i];
		if (!visited_base_classes.find(base_class->get_classname(), 0)) {
			base_classes.append(base_class);
			base_classes.append_array(_generate_base_class_list(base_class, visited_base_classes));
		}
		else
			UtilityFunctions::printerr("Entity '", entity_def->get_classname(), "' contains cycle/duplicate to Entity '", base_class->get_classname(), "'");
	}

	return base_classes;
}

void QodotFGDFile::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_export_file", "export_file"), &QodotFGDFile::set_export_file);
	ClassDB::bind_method(D_METHOD("get_export_file"), &QodotFGDFile::get_export_file);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "export_file"), "set_export_file", "get_export_file");

	ClassDB::bind_method(D_METHOD("set_target_folder", "target_folder"), &QodotFGDFile::set_target_folder);
	ClassDB::bind_method(D_METHOD("get_target_folder"), &QodotFGDFile::get_target_folder);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "target_folder", PROPERTY_HINT_GLOBAL_DIR), "set_target_folder", "get_target_folder");

	ClassDB::bind_method(D_METHOD("set_fgd_name", "fgd_name"), &QodotFGDFile::set_fgd_name);
	ClassDB::bind_method(D_METHOD("get_fgd_name"), &QodotFGDFile::get_fgd_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "fgd_name"), "set_fgd_name", "get_fgd_name");

	ClassDB::bind_method(D_METHOD("set_base_fgd_files", "base_fgd_files"), &QodotFGDFile::set_base_fgd_files);
	ClassDB::bind_method(D_METHOD("get_base_fgd_files"), &QodotFGDFile::get_base_fgd_files);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "base_fgd_files", PROPERTY_HINT_ARRAY_TYPE, "QodotFGDFile"), "set_base_fgd_files", "get_base_fgd_files");

	ClassDB::bind_method(D_METHOD("set_entity_definitions", "entity_definitions"), &QodotFGDFile::set_entity_definitions);
	ClassDB::bind_method(D_METHOD("get_entity_definitions"), &QodotFGDFile::get_entity_definitions);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "entity_definitions", PROPERTY_HINT_ARRAY_TYPE, "QodotFGDClass"), "set_entity_definitions", "get_entity_definitions");
}