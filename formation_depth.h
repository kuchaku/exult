// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef EXULT_FORMATION_DEPTH_H
#define EXULT_FORMATION_DEPTH_H
#include <algorithm>
#include <unordered_set>
#include <utility>
#include <vector>

// Temporary, render-only dependency overrides. An edge means "paint second first".
// Never remove an environmental edge; reject a pair if it would create a new cycle.
template<class Object> class Formation_depth {
	using Pair = std::pair<Object*,Object*>;
	std::vector<Pair> edges;
	bool reaches(Object* from,Object* to,std::unordered_set<Object*>& seen) const {
		if (from == to) return true;
		if (!from || !seen.insert(from).second) return false;
		for (auto* dep : from->get_dependencies())
			if (dep && !suppressed(from,dep) && reaches(dep,to,seen)) return true;
		for (auto [front,back] : edges)
			if (front == from && reaches(back,to,seen)) return true;
		return false;
	}
public:
	bool suppressed(Object* from,Object* dep) const {
		return std::find(edges.begin(),edges.end(),Pair(dep,from)) != edges.end();
	}
	bool add(Object* front,Object* back) {
		edges.emplace_back(front,back);
		std::unordered_set<Object*> seen;
		if (reaches(back,front,seen)) { edges.pop_back(); return false; }
		return true;
	}
	template<class F> void before(Object* front,F f) const {
		for (auto [a,b] : edges) if (a == front) f(b);
	}
};
#endif
