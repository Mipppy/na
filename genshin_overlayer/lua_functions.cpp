#include "lua_functions.hpp"
#include "keybinding.hpp"
#include "helpers.hpp"
#include "extensions.hpp"
#include "screen_capture.hpp"

namespace LuaFunctions {
	void registerLuaFunctions(sol::state& luaState) {
		luaState.set_function("ImGUI_Text", ImGUI_Text);
		luaState.set_function("ImGUI_Button", ImGUI_Button);
		luaState.set_function("ImGUI_Image", ImGUI_Image);
		luaState.set_function("IsProgramHidden", IsProgramHidden);
		luaState.set_function("RegisterKeybind", RegisterKeybind);
		luaState.set_function("DeleteKeybind", DeleteKeybind);
		luaState.set_function("LoadTexture", LoadTextureFromFileLua);
		luaState["KeybindFlags"] = luaState.create_table_with(
			"None", Keybindings::KeybindFlags_None,
			"ProcessWhileHidden", Keybindings::KeybindFlags_ProcessWhileHidden
		);
		//luaState.new_usertype<Capture::ScreenCapture>("ScreenCapture",
		//	sol::constructors<Capture::ScreenCapture()>(), 
		//	"Start", &Capture::ScreenCapture::Start,
		//	"Stop", &Capture::ScreenCapture::Stop,
		//	"GetNextFrame", &Capture::ScreenCapture::GetNextFrame
		//);
	}
	void ImGUI_Text(const std::string& str) {
		ImGui::Text("%s", str.c_str());
	}
	void ImGUI_Button(const std::string& label, std::function<void()> callback) {
		if (ImGui::Button(label.c_str())) {
			callback();
		}
	}
	void ImGUI_Image(GLuint textureID, float width, float height) {
		ImGui::Image((void*)(intptr_t)textureID, ImVec2(width, height));
	}
	bool IsProgramHidden()
	{
		return false;
	}
	void RegisterKeybind(int glfwKey, std::function<void()> callbackFunction, Keybindings::KeybindFlags flags) {
		Keybindings::CreateKeybind(glfwKey, callbackFunction, flags);
	}
	void DeleteKeybind(int glfwKey) {
		Keybindings::DeleteKeybind(glfwKey);
	}
	void DefineExtensionSetting(const std::string& id,
		const std::string& label,
		const std::string& type,
		sol::object defaultValue)
	{
		auto extPtr = Extensions::currentExtension;
		if (!extPtr) {
			std::cerr << "Error: No current extension while defining setting!" << std::endl;
			return;
		}

		if (extPtr->settings.find(id) != extPtr->settings.end()) 
			return;

		Extensions::ExtensionSetting s;
		s.id = id;
		s.label = label;

		if (type == "bool") {
			s.type = Extensions::ExtensionSettingTypes::Bool;
			s.defaultValue = defaultValue.as<bool>();
		}
		else if (type == "int") {
			s.type = Extensions::ExtensionSettingTypes::Int;
			s.defaultValue = defaultValue.as<int>();
		}
		else if (type == "float") {
			s.type = Extensions::ExtensionSettingTypes::Float;
			s.defaultValue = defaultValue.as<float>();
		}
		else if (type == "string") {
			s.type = Extensions::ExtensionSettingTypes::String;
			s.defaultValue = defaultValue.as<std::string>();
		}
		else {
			std::cerr << "Unknown setting type: " << type << std::endl;
			return;
		}

		s.value = s.defaultValue;
		extPtr->settings[id] = s;
	}

	std::tuple<GLuint, int, int> LoadTextureFromFileLua(const std::string& path) {
		int width = 0, height = 0;
		GLuint tex = Helpers::loadTextureFromFile(path, width, height);
		return { tex, width, height };
	}

}

