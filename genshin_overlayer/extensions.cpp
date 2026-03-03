#include "extensions.hpp"
#include "helpers.hpp"
#include <GL/glew.h>
#include <filesystem>
#include <iostream>
#include <sol/sol.hpp>


namespace Extensions {
    std::vector<std::unique_ptr<Extension>> registeredExtensions;
    sol::state globalLuaState;
    Extension* currentExtension = nullptr;

	void initExtensions() {
        findAndLoadExtensions();

	};
	
	void destroyExtensions() {
	
	};

	void frameUpdateExtensions() {

	};

    void configureSettings() {
        for (auto& ext : registeredExtensions) {
            if (ext->registerSettings) {
                ext->registerSettings();
			}
        }
    }

	void findAndLoadExtensions() {
        std::filesystem::path extensionsRoot = "extensions";

        if (!std::filesystem::exists(extensionsRoot)) {
            std::filesystem::create_directory(extensionsRoot);
            return;
        }

        for (const auto& dirEntry : std::filesystem::directory_iterator(extensionsRoot)) {
            if (dirEntry.is_directory()) {
                std::filesystem::path scriptPath = dirEntry.path() / "main.lua";

                if (std::filesystem::exists(scriptPath)) {
                    std::cout << "Found extension in: " << dirEntry.path().filename() << std::endl;

                    loadLuaExtension(scriptPath.string(), dirEntry.path().string());
                }
            }
        }
	};

    void loadLuaExtension(const std::string& scriptPath, const std::string& folderPath) {
        auto ext = std::make_unique<Extension>();
        currentExtension = ext.get();

        sol::environment env(globalLuaState, sol::create, globalLuaState.globals());
        env["WORKING_DIR"] = folderPath + "/";

        try {
            auto load_result = globalLuaState.load_file(scriptPath);
            if (!load_result.valid()) return;

            sol::function script_func = load_result;
            env.set_on(script_func);
            script_func();

            sol::optional<sol::table> meta = env["metadata"];
            if (meta) {
                ext->name = meta->get_or("name", std::string("Unknown"));
                ext->description = meta->get_or("description", std::string("No description."));
                ext->author = meta->get_or("author", std::string("Unknown"));
                ext->version = meta->get_or("version", std::string("1.0.0"));
            }
            else {
                ext->name = std::filesystem::path(folderPath).filename().string();
            }

            std::filesystem::path iconPath = std::filesystem::path(folderPath) / "icon.png";
            if (std::filesystem::exists(iconPath)) {
                ext->extensionImage = Helpers::loadTextureFromFile(iconPath.string(), ext->extensionImageWidth, ext->extensionImageHeight);
            }

            auto map_func = [&](const char* luaName, std::function<void()>& target) {
                sol::optional<sol::protected_function> f = env[luaName];
                if (f) {
                    target = [f]() {
                        auto result = f->call();
                        if (!result.valid()) {
                            sol::error err = result;
                            std::cerr << "Lua Runtime Error: " << err.what() << std::endl;
                        }
                        };
                }
                };

            map_func("Init", ext->initializeFunction);
            map_func("Update", ext->updateFunction);
            map_func("RegisterSettins", ext->registerSettings);
            map_func("Shutdown", ext->shutdownFunction);

            registeredExtensions.push_back(std::move(ext));

            if (registeredExtensions.back()->initializeFunction) {
                registeredExtensions.back()->initializeFunction();
            }

        }
        catch (const sol::error& e) {
            std::cerr << "Mod Loading Error: " << e.what() << std::endl;
        }
		currentExtension = nullptr;
    }

    void createGlobalLuaState() {
        globalLuaState.open_libraries(sol::lib::base, sol::lib::package, sol::lib::math);
        


	}
}