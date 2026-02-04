#pragma once

#include <stdexcept>
#include <initializer_list>
#include <queue>
#include <vector>
#include <map>
#include <tuple>
#include <utility>
#include <optional>
#include <algorithm>
#include <concepts>
#include <cstddef>

template <typename ValueType, std::integral WeightType>
class dijkstra_graph
{
	using vec_type = std::vector<std::pair<ValueType, WeightType>>;

public:

	//CONSTRUCTORS & STUFF

	dijkstra_graph() = default;

	dijkstra_graph(std::initializer_list<std::tuple<ValueType, ValueType, WeightType>> edges)
		: m_edgeCount{0}, m_nodeCount{0}
	{
		for (const auto& [start, end, cost] : edges)
			emplace_edge(start, end, cost);
	}

	//METHODS & STUFF

	constexpr std::size_t edge_count() const noexcept
	{
		return m_edgeCount;
	}

	constexpr std::size_t node_count() const noexcept
	{
		return m_nodeCount;
	}

	std::pair<std::vector<ValueType>, WeightType> shortest_path(
		const ValueType& start, const ValueType& end
	) const
	{
		if (!node_exists(start) || !node_exists(end))
			throw std::invalid_argument{
				"One or both of the requested nodes do not exist in the graph"
			};

		// edge_type: [node, prev, cost]
		using edge_type = std::tuple<ValueType, std::optional<ValueType>, WeightType>;
		
		auto cmp = [](const edge_type& lArg, const edge_type& rArg) {
			return std::get<2>(lArg) > std::get<2>(rArg);
		};
		std::priority_queue<edge_type, std::vector<edge_type>, decltype(cmp)> pq{ cmp };
		pq.emplace(start, std::optional<ValueType>{}, 0);

		std::map<ValueType, ValueType> nodeToPrev;
		std::map<ValueType, WeightType> nodeToCost;
		nodeToCost[start] = 0;

		while (!pq.empty())
		{
			const auto [node, prev, cost] = pq.top();
			pq.pop();

			auto addToPq = [&pq, cost, start = node, m_adjacencyList = m_adjacencyList]() {
				for (const auto& [end, edgeCost] : m_adjacencyList.at(start))
					pq.emplace(end, start, cost + edgeCost);
			};

			if (!prev)
				addToPq();
			else if (!nodeToCost.contains(node) || (cost < nodeToCost.at(node)))
			{
				nodeToCost[node] = cost;
				nodeToPrev[node] = *prev;
				addToPq();
			}
		}

		std::vector<ValueType> nodes;
		ValueType node = end;
		while (node != start)
		{
			if (!nodeToPrev.contains(node))
				throw std::runtime_error{ "Requested path does not exist" };

			nodes.push_back(node);
			node = nodeToPrev[node];
		}
		nodes.push_back(start);
		std::reverse(nodes.begin(), nodes.end());

		return std::make_pair(nodes, nodeToCost[end]);
	}

	bool node_exists(const ValueType& value) const noexcept
	{
		return m_adjacencyList.contains(value);
	}

	bool edge_exists(const ValueType& start, const ValueType& end) const noexcept
	{
		try
		{
			[[maybe_unused]] const auto iter1 = GetNeighborIterator(start, end);
			[[maybe_unused]] const auto iter2 = GetNeighborIterator(end, start);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}

	void emplace_edge(const ValueType& start, const ValueType& end, WeightType cost)
	{
		if (edge_exists(start, end))
			throw std::runtime_error{ "Given edge already exists" };

		if (!node_exists(start))
			++m_nodeCount;
		
		if (!node_exists(end))
			++m_nodeCount;

		m_adjacencyList[start].emplace_back(end, cost);
		m_adjacencyList[end].emplace_back(start, cost);
		++m_edgeCount;
	}

	void update_edge_weight(const ValueType& start, const ValueType& end, WeightType cost)
	{
		// will throw if necessary:
		GetNeighborIterator(start, end)->second = cost;
		GetNeighborIterator(end, start)->second = cost;
	}

	void remove_node(const ValueType& value)
	{
		if (!node_exists(value))
			throw std::runtime_error{ "Requested node doesn't exist in graph" };

		const vec_type& vec{ m_adjacencyList.at(value) };
		for (const auto& [node, _] : vec)
			remove_edge(value, node); // will decrement node/edge counts

		m_adjacencyList.erase(m_adjacencyList.find(value));
		--m_nodeCount;
	}

	void remove_edge(const ValueType& start, const ValueType& end)
	{
		// will throw if necessary:
		const auto iter1 = GetNeighborIterator(start, end);
		const auto iter2 = GetNeighborIterator(end, start);

		m_adjacencyList[start].erase(iter1);
		if (m_adjacencyList[start].empty())
		{
			m_adjacencyList.erase(m_adjacencyList.find(start));
			--m_nodeCount;
		}

		m_adjacencyList[end].erase(iter2);
		if (m_adjacencyList[end].empty())
		{
			m_adjacencyList.erase(m_adjacencyList.find(end));
			--m_nodeCount;
		}

		--m_edgeCount;
	}

	void clear()
	{
		m_adjacencyList.clear();
		m_edgeCount = m_nodeCount = 0;
	}

private:

	vec_type::iterator GetNeighborIterator(const ValueType& start, const ValueType& end)
	{
		if (!m_adjacencyList.contains(start))
			throw std::invalid_argument{ "Graph does not contain requested edge" };

		const vec_type& vec{ m_adjacencyList.at(start) };
		const auto iter = std::find_if(vec.begin(), vec.end(), [&end](const auto& p) {
			return p.first == end;
		});

		if (iter == vec.end())
			throw std::invalid_argument{ "Graph does not contain requested edge" };

		return iter;
	}

	vec_type::const_iterator GetNeighborIterator(const ValueType& start, const ValueType& end) const
	{
		if (!m_adjacencyList.contains(start))
			throw std::invalid_argument{ "Graph does not contain requested edge" };

		const vec_type& vec{ m_adjacencyList.at(start) };
		const auto iter = std::find_if(vec.begin(), vec.end(), [&end](const auto& p) {
			return p.first == end;
		});

		if (iter == vec.end())
			throw std::invalid_argument{ "Graph does not contain requested edge" };

		return iter;
	}

	std::map<ValueType, vec_type> m_adjacencyList;
	std::size_t m_edgeCount;
	std::size_t m_nodeCount;
};