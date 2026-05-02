#include "../../core/Qodot.h"

QodotFGDClass::QodotFGDClass() {
	meta_properties["size"] = AABB(Vector3(-8.0f, -8.0f, -8.0f), Vector3(8.0f, 8.0f, 8.0f));
	meta_properties["color"] = Color(0.8f, 0.8f, 0.8f);
}
QodotFGDClass::~QodotFGDClass() {}

// Class Options
void QodotFGDClass::set_classname(String _classname) { classname = _classname; }
String QodotFGDClass::get_classname() { return classname; }
void QodotFGDClass::set_description(String _description) { description = _description; }
String QodotFGDClass::get_description() { return description; }
void QodotFGDClass::set_qodot_internal(bool is_internal) { qodot_internal = is_internal; }
bool QodotFGDClass::get_qodot_internal() { return qodot_internal; }
void QodotFGDClass::set_base_classes(TypedArray<QodotFGDClass> _base_classes) { base_classes = _base_classes; }
TypedArray<QodotFGDClass> QodotFGDClass::get_base_classes() { return base_classes; }
void QodotFGDClass::set_class_properties(Dictionary _class_properties) { class_properties = _class_properties; }
Dictionary QodotFGDClass::get_class_properties() { return class_properties; }
void QodotFGDClass::set_class_property_descriptions(Dictionary _class_property_descriptions) { class_property_descriptions = _class_property_descriptions; }
Dictionary QodotFGDClass::get_class_property_descriptions() { return class_property_descriptions; }
void QodotFGDClass::set_meta_properties(Dictionary _meta_properties) { meta_properties = _meta_properties; }
Dictionary QodotFGDClass::get_meta_properties() { return meta_properties; }

// Node Options
void QodotFGDClass::set_node_class(String _node_class) { node_class = _node_class; }
String QodotFGDClass::get_node_class() { return node_class; }
void QodotFGDClass::set_transient_node(bool is_transient) { transient_node = is_transient; }
bool QodotFGDClass::get_transient_node() { return transient_node; }

String QodotFGDClass::build_def_text() {
	// Class prefix
	String res = prefix;

	// Meta properties
	String base_str = "";
	Dictionary meta_props = meta_properties.duplicate();

	for (int i = 0; i < base_classes.size(); i++) {
		Ref<QodotFGDClass> base_class = base_classes[i];
		base_str += base_class->classname;
		if (i < base_classes.size() - 1)
			base_str += ",";
	}

	if (base_str != "")
		meta_props["base"] = base_str;

	Array props = meta_props.keys();
	for (int i = 0; i < props.size(); i++) {
		Variant value = meta_props[props[i]];
		res += " " + String(props[i]) + "(";

		Array val_arr;

		switch (value.get_type()) {
		case Variant::AABB:
			val_arr.append(AABB(value).position.x);
			val_arr.append(AABB(value).position.y);
			val_arr.append(AABB(value).position.z);
			val_arr.append(AABB(value).size.x);
			val_arr.append(AABB(value).size.y);
			val_arr.append(AABB(value).size.z);
			res += String("%s %s %s, %s %s %s").format(val_arr, "%s");
			break;
		case Variant::COLOR:
			val_arr.append(Color(value).get_r8());
			val_arr.append(Color(value).get_g8());
			val_arr.append(Color(value).get_b8());
			res += String("%s %s %s").format(val_arr, "%s");
			break;
		case Variant::STRING:
			res += String(value);
			break;
		}

		res += ")";
	}

	res += " = " + classname;

	String normalized_description = description.replace("\n", " ").strip_edges();
	if (normalized_description != "")
		res += " : \"" + normalized_description + "\" ";

	res += "[" + QodotUtil::newline();

	// Class properties
	props = class_properties.keys();
	for (int i = 0; i < props.size(); i++) {
		Variant value = class_properties[props[i]];

		String prop_type = "";
		String prop_val = "";
		String prop_description = class_property_descriptions.has(props[i]) ? String(class_property_descriptions[props[i]]) : String("");
		Array val_arr;

		switch (value.get_type()) {
		case Variant::INT:
			prop_type = "integer";
			prop_val = value.stringify();
			break;
		case Variant::FLOAT:
			prop_type = "float";
			prop_val = "\"" + value.stringify() + "\"";
			break;
		case Variant::STRING:
			prop_type = "string";
			prop_val = "\"" + (String)value + "\"";
			break;
		case Variant::VECTOR3:
			prop_type = "string";
			val_arr.append(Vector3(value).x);
			val_arr.append(Vector3(value).y);
			val_arr.append(Vector3(value).z);
			prop_val = String("\"%s %s %s\"").format(val_arr, "%s");
			break;
		case Variant::COLOR:
			prop_type = "color255";
			val_arr.append(Color(value).get_r8());
			val_arr.append(Color(value).get_g8());
			val_arr.append(Color(value).get_b8());
			prop_val = String("\"%s %s %s\"").format(val_arr, "%s");
			break;
		case Variant::DICTIONARY: {
				prop_type = "choices";
				prop_val = "[\n";
				Array choices = Dictionary(value).keys();
				for (int c = 0; c < choices.size(); c++) {
					Variant choice_val = Dictionary(value)[choices[c]];
					prop_val += "\t\t" + choice_val.stringify() + " : \"";
				}
				prop_val += "\t]";
			}
			break;
		case Variant::ARRAY:
			prop_type = "flags";
			prop_val = "[\n";
			for (int i = 0; i < Array(value).size(); i++)
				prop_val += "\t\t" + Array(Array(value)[i])[1].stringify() + "\" : " + (Array(Array(value)[i])[2] ? "1" : "0") + "\n";
			prop_val += "\t]";
			break;
		case Variant::NODE_PATH:
			prop_type = "target_destination";
			break;
		case Variant::OBJECT:
			prop_type = "target_source";
			break;
		}

		if (prop_val.length()) {
			res += "\t" + String(props[i]) + "(" + prop_type + ")";

			if (value.get_type() != Variant::ARRAY)
				res += " : \"" + prop_description + "\" ";

			if (value.get_type() == Variant::DICTIONARY || value.get_type() == Variant::ARRAY)
				res += " = ";
			else
				res += " : ";

			res += prop_val + QodotUtil::newline();
		}
	}
	res += "]" + QodotUtil::newline();
	return res;
}

void QodotFGDClass::_bind_methods() {
	ADD_GROUP("Class Options", "");

	ClassDB::bind_method(D_METHOD("set_classname", "classname"), &QodotFGDClass::set_classname);
	ClassDB::bind_method(D_METHOD("get_classname"), &QodotFGDClass::get_classname);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "classname"), "set_classname", "get_classname");

	ClassDB::bind_method(D_METHOD("set_description", "description"), &QodotFGDClass::set_description);
	ClassDB::bind_method(D_METHOD("get_description"), &QodotFGDClass::get_description);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "description"), "set_description", "get_description");

	ClassDB::bind_method(D_METHOD("set_qodot_internal", "is_internal"), &QodotFGDClass::set_qodot_internal);
	ClassDB::bind_method(D_METHOD("get_qodot_internal"), &QodotFGDClass::get_qodot_internal);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "qodot_internal"), "set_qodot_internal", "get_qodot_internal");

	ClassDB::bind_method(D_METHOD("set_base_classes", "base_classes"), &QodotFGDClass::set_base_classes);
	ClassDB::bind_method(D_METHOD("get_base_classes"), &QodotFGDClass::get_base_classes);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "base_classes", PROPERTY_HINT_RESOURCE_TYPE, "QodotFGDClass"), "set_base_classes", "get_base_classes");

	ClassDB::bind_method(D_METHOD("set_class_properties", "class_properties"), &QodotFGDClass::set_class_properties);
	ClassDB::bind_method(D_METHOD("get_class_properties"), &QodotFGDClass::get_class_properties);
	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "class_properties"), "set_class_properties", "get_class_properties");

	ClassDB::bind_method(D_METHOD("set_class_property_descriptions", "class_property_descriptions"), &QodotFGDClass::set_class_property_descriptions);
	ClassDB::bind_method(D_METHOD("get_class_property_descriptions"), &QodotFGDClass::get_class_property_descriptions);
	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "class_property_descriptions"), "set_class_property_descriptions", "get_class_property_descriptions");

	ClassDB::bind_method(D_METHOD("set_meta_properties", "meta_properties"), &QodotFGDClass::set_meta_properties);
	ClassDB::bind_method(D_METHOD("get_meta_properties"), &QodotFGDClass::get_meta_properties);
	ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "meta_properties"), "set_meta_properties", "get_meta_properties");

	ADD_GROUP("Node Options", "");

	ClassDB::bind_method(D_METHOD("set_node_class", "node_class"), &QodotFGDClass::set_node_class);
	ClassDB::bind_method(D_METHOD("get_node_class"), &QodotFGDClass::get_node_class);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "node_class"), "set_node_class", "get_node_class");

	ClassDB::bind_method(D_METHOD("set_transient_node", "is_transient"), &QodotFGDClass::set_transient_node);
	ClassDB::bind_method(D_METHOD("get_transient_node"), &QodotFGDClass::get_transient_node);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "transient_node"), "set_transient_node", "get_transient_node");
}