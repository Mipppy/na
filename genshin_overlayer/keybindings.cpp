#include <vector>
#include "keybinding.hpp"
#include <functional>
#include <memory>
#include <algorithm>

namespace Keybindings {
	std::vector<std::unique_ptr<Keybind>> keybinds;

	void CreateKeybind(int glfwKey, std::function<void()> callbackFunction, KeybindFlags flags) {
		if (DoesKeybindExist(glfwKey) != nullptr) {
			return; 
		}
		keybinds.push_back(std::make_unique<Keybind>(glfwKey, callbackFunction, flags));
	}

	void ProcessKeybindings(GLFWwindow* window) {
		for (auto& keybind : keybinds) {
			keybind->Update(window);
		}
	}

	void DeleteKeybind(int glfwKey) {
		keybinds.erase(std::remove_if(keybinds.begin(), keybinds.end(),
			[glfwKey](const std::unique_ptr<Keybind>& keybind) {
				return keybind->GetKey() == glfwKey;
			}), keybinds.end());
	}

	Keybind* DoesKeybindExist(int glfwKey) {
		for (auto& keybind : keybinds) {
			if (keybind->GetKey() == glfwKey) {
				return keybind.get();
			}
		}
		return nullptr;
	}
}