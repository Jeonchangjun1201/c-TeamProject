#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

class ScopedConnection
{
public:
	ScopedConnection() = default;
	explicit ScopedConnection(std::function<void()> disconnectFn)
		: m_disconnect(std::move(disconnectFn))
	{
	}
	~ScopedConnection()
	{
		Reset();
	}

	ScopedConnection(const ScopedConnection&) = delete;
	ScopedConnection& operator=(const ScopedConnection&) = delete;

	ScopedConnection(ScopedConnection&& other) noexcept
		: m_disconnect(std::move(other.m_disconnect))
	{
		other.m_disconnect = nullptr;
	}

	ScopedConnection& operator=(ScopedConnection&& other) noexcept
	{
		if (this != &other)
		{
			Reset();
			m_disconnect = std::move(other.m_disconnect);
			other.m_disconnect = nullptr;
		}
		return *this;
	}

	void Reset()
	{
		if (m_disconnect)
		{
			auto fn = std::move(m_disconnect);
			m_disconnect = nullptr;
			fn();
		}
	}

	bool Connected() const { return static_cast<bool>(m_disconnect); }

private:
	std::function<void()> m_disconnect;
};

template<typename... Args>
class Signal
{
private:
	struct Slot
	{
		uint64_t id = 0;
		std::function<void(Args...)> callback;
		bool alive = true;
	};

	struct State
	{
		uint64_t nextId = 1;
		int emitDepth = 0;
		bool needsCompact = false;
		std::vector<Slot> slots;

		void Disconnect(uint64_t id)
		{
			for (auto& slot : slots)
			{
				if (slot.id == id && slot.alive)
				{
					slot.alive = false;
					slot.callback = nullptr;
					needsCompact = true;
					break;
				}
			}
			if (emitDepth == 0 && needsCompact)
			{
				Compact();
			}
		}

		void Compact()
		{
			std::erase_if(slots, [](const Slot& s) { return !s.alive; });
			needsCompact = false;
		}
	};

public:
	Signal()
		: m_state(std::make_shared<State>())
	{
	}

	Signal(const Signal&) = delete;
	Signal& operator=(const Signal&) = delete;
	Signal(Signal&&) noexcept = default;
	Signal& operator=(Signal&&) noexcept = default;

	[[nodiscard]] ScopedConnection Connect(std::function<void(Args...)> fn)
	{
		if (!m_state)
			m_state = std::make_shared<State>();

		const uint64_t id = m_state->nextId++;
		m_state->slots.push_back(Slot{ id, std::move(fn), true });

		std::weak_ptr<State> weakState = m_state;
		return ScopedConnection([weakState, id]()
		{
			if (auto state = weakState.lock())
			{
				state->Disconnect(id);
			}
		});
	}

	void Emit(Args... args) const
	{
		if (!m_state || m_state->slots.empty())
			return;

		// Hold strong reference in case a callback destroys the Signal owner mid-emit
		auto state = m_state;
		++state->emitDepth;
		const size_t count = state->slots.size();
		for (size_t i = 0; i < count; ++i)
		{
			if (!state->slots[i].alive || !state->slots[i].callback)
				continue;
			// Copy callback so reallocation from Connect() inside Emit() cannot invalidate it
			auto cb = state->slots[i].callback;
			cb(args...);
		}
		--state->emitDepth;

		if (state->emitDepth == 0 && state->needsCompact)
		{
			state->Compact();
		}
	}

	void Clear()
	{
		if (!m_state)
			return;
		for (auto& slot : m_state->slots)
		{
			slot.alive = false;
			slot.callback = nullptr;
		}
		m_state->needsCompact = true;
		if (m_state->emitDepth == 0)
		{
			m_state->Compact();
		}
	}

private:
	std::shared_ptr<State> m_state;
};
