export module tachyon_pipeline_context;

import std;

export namespace Tachyon::Application {
	struct PipelineContext {
		std::stop_token stopToken{};
	};
}