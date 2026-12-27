export module tachyon_singleton;
export namespace TachyonSingleton {
	template <typename T>
	class Singleton {
	public:
		static T& GetInstance() {
			static T instance;
			return instance;
		}
		// Prevent copying or moving
		Singleton(const Singleton&) = delete;
		Singleton& operator=(const Singleton&) = delete;
		Singleton(Singleton&&) = delete;
		Singleton& operator=(Singleton&&) = delete;

	protected:
		// Protected so only derived classes can construct/destruct
		Singleton() = default;
		~Singleton() = default;
	};
}

