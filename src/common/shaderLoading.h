#ifndef KYTY_COMMON_SHADER_LOADING_H_
#define KYTY_COMMON_SHADER_LOADING_H_

#include <array>
#include <chrono>
#include <cstdint>
#include <mutex>

namespace Common::ShaderLoading {

inline uint64_t NowMs() {
	return std::chrono::duration_cast<std::chrono::milliseconds>(
	           std::chrono::steady_clock::now().time_since_epoch())
	    .count();
}

struct Snapshot {
	// Stage indices follow ShaderType: unknown, VS, PS, CS, GS, LS, HS, TES.
	std::array<uint64_t, 8> modules {};
	uint64_t                shaders_active      = 0;
	uint64_t                pipelines_active    = 0;
	uint64_t                pipelines_completed = 0;
	uint64_t                modules_restored    = 0;
	uint64_t                latest_hash         = 0;
	uint64_t                latest_stage        = 0;
	uint64_t                busy_since_ms       = 0;
	uint64_t                last_activity_ms    = 0;
	uint64_t                revision            = 0;
	uint64_t                warmup_done         = 0;
	uint64_t                warmup_total        = 0;
	bool                    warming_up          = false;

	uint64_t ModulesCompleted() const {
		uint64_t total = 0;
		for (auto count: modules)
			total += count;
		return total;
	}
	bool Visible(uint64_t now) const {
		return shaders_active != 0 || pipelines_active != 0 || warming_up ||
		       (last_activity_ms != 0 && now >= last_activity_ms && now - last_activity_ms < 1500);
	}
};

inline std::mutex g_mutex;
inline Snapshot   g_state;

inline Snapshot Read() {
	std::scoped_lock lock(g_mutex);
	return g_state;
}

// Never takes a renderer/cache lock. The present and SDL threads may sample this
// while a compiler or graphics driver call blocks on another thread.
class Activity {
public:
	explicit Activity(bool pipeline, uint64_t stage = 0, uint64_t hash = 0)
	    : m_pipeline(pipeline), m_stage(stage) {
		std::scoped_lock lock(g_mutex);
		if (g_state.shaders_active + g_state.pipelines_active == 0) g_state.busy_since_ms = NowMs();
		++(pipeline ? g_state.pipelines_active : g_state.shaders_active);
		if (!pipeline) {
			g_state.latest_stage = stage;
			g_state.latest_hash  = hash;
		}
		g_state.last_activity_ms = NowMs();
		++g_state.revision;
	}
	~Activity() {
		std::scoped_lock lock(g_mutex);
		--(m_pipeline ? g_state.pipelines_active : g_state.shaders_active);
		if (m_completed) {
			if (m_pipeline)
				++g_state.pipelines_completed;
			else if (m_stage < g_state.modules.size())
				++g_state.modules[m_stage];
		}
		g_state.last_activity_ms = NowMs();
		++g_state.revision;
	}
	void Complete() { m_completed = true; }
	Activity(const Activity&)            = delete;
	Activity& operator=(const Activity&) = delete;

private:
	bool     m_pipeline;
	uint64_t m_stage;
	bool     m_completed = false;
};

class Warmup {
public:
	explicit Warmup(uint64_t total) {
		std::scoped_lock lock(g_mutex);
		g_state.warming_up   = true;
		g_state.warmup_done  = 0;
		g_state.warmup_total = total;
		++g_state.revision;
	}
	~Warmup() {
		std::scoped_lock lock(g_mutex);
		g_state.warming_up       = false;
		g_state.last_activity_ms = NowMs();
		++g_state.revision;
	}
	void JobCompleted() {
		std::scoped_lock lock(g_mutex);
		++g_state.warmup_done;
		++g_state.revision;
	}
	void SetTotal(uint64_t total) {
		std::scoped_lock lock(g_mutex);
		g_state.warmup_total = total;
		++g_state.revision;
	}
	Warmup(const Warmup&)            = delete;
	Warmup& operator=(const Warmup&) = delete;
};

inline uint64_t VisualRevision() {
	const auto state = Read();
	const auto now   = NowMs();
	// Refresh elapsed-time text even when the guest submits no new frames.
	return state.revision + (state.Visible(now) ? now / 100 : 0);
}

inline void ModuleRestored() {
	std::scoped_lock lock(g_mutex);
	++g_state.modules_restored;
	++g_state.revision;
}

} // namespace Common::ShaderLoading
#endif
