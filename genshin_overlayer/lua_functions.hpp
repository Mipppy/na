#include <GL/glew.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <GLFW/glfw3.h>
#include <sol/sol.hpp>
#include <string>
#include <functional>
#include "keybinding.hpp"

namespace LuaFunctions {
	void registerLuaFunctions(sol::state& luaState);
	
	void ImGUI_Text(const std::string& str);
	void ImGUI_Button(const std::string& label, std::function<void()> callback);
	void ImGUI_Image(GLuint textureID, float width, float height);
	bool IsProgramHidden();
	void RegisterKeybind(int glfwKey, std::function<void()> callbackFunction, Keybindings::KeybindFlags flags);
	void DeleteKeybind(int glfwKey);
	void DefineExtensionSetting(const std::string& id, const std::string& label, const std::string& type, sol::object defaultValue);
	std::tuple<GLuint, int, int> LoadTextureFromFileLua(const std::string& path);
}