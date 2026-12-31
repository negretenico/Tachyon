export module tachyon_shutdown_handler;

import win32_adapter;
import std;

export namespace Tachyon::Shutdown {
	struct Handler {
		Handler() {
			if (!Win32::SetConsoleCtrlHandler(&Handler::CtrlHandler, true)) {
				throw std::runtime_error("Cannot set the control handler");
			}
		}

		~Handler() {
			Win32::SetConsoleCtrlHandler(&Handler::CtrlHandler, false);
		}

		Handler(const Handler&) = delete;
		Handler& operator=(const Handler&) = delete;
		Handler(Handler&&) = delete;
		Handler& operator=(Handler&&) = delete;

		[[nodiscard]] bool shouldShutdown() const noexcept {
			return shutdown_.test(std::memory_order_acquire);
		}

		void waitForShutdown() const noexcept {
			shutdown_.wait(false, std::memory_order_acquire);
		}

	private:
		static inline std::atomic_flag shutdown_{};

		static Win32::BOOL __stdcall CtrlHandler(Win32::DWORD ctrl_type) noexcept {
			switch (ctrl_type) {
			case Win32::ctrl_c_event:
			case Win32::ctrl_break_event:
			case Win32::ctrl_close_event:
				shutdown_.test_and_set(std::memory_order_release);
				shutdown_.notify_all();
				return true;
			default:
				return false;
			}
		}
	};
}
