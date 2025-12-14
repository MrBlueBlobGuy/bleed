#pragma once
#include "core/window.h"
#include "pch.h"
#include "spdlog/spdlog.h"

namespace bleed::core {
	class main_window : public window {
	public:
		main_window(const window_config& config);
		~main_window() override;
		void poll_events() override;
		void update() override;
		auto on_start() -> void override;
		GLFWwindow* get_glfw_window() const;
	private:
		GLFWwindow* glfw_window_ = nullptr;
		bool glfw_initialized_ = false;
	};
}

