#pragma once
#include "core/window.h"
#include "GLFW/glfw3.h"
#include "spdlog/spdlog.h"

namespace bleed::core {
	class main_window : public window {
	public:
		main_window(const window_config& config);
		~main_window() override;
		void poll_events() override;
		void update() override;
		void on_start() override;
		GLFWwindow* get_glfw_window() const;
	private:
		GLFWwindow* glfw_window_ = nullptr;
		bool glfw_initialized_ = false;
	};
}

