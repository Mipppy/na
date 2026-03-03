#pragma once
#include <GL/glew.h>
#include <functional>
#include <string>
#include <vector>
#include <variant>
#include <sol/sol.hpp>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>

namespace Extensions {
	enum class ExtensionSettingTypes {
		Bool,
		Int,
		Float,
		String
	};

	struct ExtensionSetting {
		std::string id;
		std::string label;
		ExtensionSettingTypes type;

		std::variant<bool, int, float, std::string> defaultValue;
		std::variant<bool, int, float, std::string> value;
	};

	class Extension {
	public:
		std::string name;
		std::string description;
		std::string author;
		std::string version;
		std::unordered_map<std::string, ExtensionSetting> settings;
		std::unique_ptr<sol::state> luaState;
		std::function<void()> initializeFunction;
		std::function<void()> shutdownFunction;
		std::function<void()> registerSettings;
		std::function<void()> updateFunction;
		GLuint extensionImage = 0;
		int extensionImageWidth = 0;
		int extensionImageHeight = 0;
		static constexpr int extensionImageDisplaySize = 64;
	};


	extern std::vector<std::unique_ptr<Extension>> registeredExtensions;
	extern sol::state globalLuaState;
	extern Extension* currentExtension;
	extern void initExtensions();
	extern void destroyExtensions();
	extern void frameUpdateExtensions();
	extern void findAndLoadExtensions();
	extern void configureSettings();
	extern void loadLuaExtension(const std::string& scriptPath, const std::string& folderPath);
	extern void createGlobalLuaState();


}