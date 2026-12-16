#pragma once
#include <deque>
#include "Game/Mining/HitTypes.h"

class HitQueue
{
public:
	void Push(const HitRequest& request)
	{
		if (m_queue.size() >= MAX_QUEUE_SIZE)
			return;
		m_queue.push_back(request);
	}

	bool TryPop(HitRequest& out)
	{
		if (m_queue.empty())
			return false;
		out = m_queue.front();
		m_queue.pop_front();
		return true;
	}


private:
	static constexpr size_t MAX_QUEUE_SIZE = 4096;
	std::deque<HitRequest> m_queue;
};
