#pragma once

#include <initializer_list>
#include <functional>
#include <random>
#include <cstddef>

template <typename ValueType>
class skip_list
{
private:

	struct Node
	{
		ValueType m_value;
		Node* m_above = nullptr;
		Node* m_left = nullptr;
		Node* m_right = nullptr;
		Node* m_below = nullptr;
	};

public:

	//CONSTRUCTORS & STUFF

	~skip_list()
	{
		clear();
	}

	skip_list() noexcept
		: m_topHead{ nullptr }, m_level{ 0 }, m_size{ 0 }
	{
	}

	skip_list(std::initializer_list<ValueType> data)
		: m_topHead{ nullptr }, m_level{ 0 }, m_size{ 0 }
	{
		for (const ValueType& value : data)
			insert(value);
	}

	skip_list(const skip_list<ValueType>& other)
		: m_topHead{ nullptr }, m_level{ 0 }, m_size{ 0 }
	{
		const Node* node = other.m_topHead;
		while (node && node->m_below)
			node = node->m_below;

		while (node)
		{
			insert(node->m_value);
			node = node->m_right;
		}
	}

	skip_list<ValueType>& operator=(const skip_list<ValueType>& other)
	{
		if (this != &other)
		{
			clear();

			const Node* node = other.m_topHead;
			while (node && node->m_below)
				node = node->m_below;

			while (node)
			{
				insert(node->m_value);
				node = node->m_right;
			}
		}

		return *this;
	}

	skip_list(skip_list<ValueType>&& other) noexcept
		: m_topHead{ other.m_topHead }, m_level{ other.m_level }, m_size{ other.m_size }
	{
		other.m_topHead = nullptr;
		other.m_level = other.m_size = 0;
	}

	skip_list<ValueType>& operator=(skip_list<ValueType>&& other) noexcept
	{
		if (this != &other)
		{
			clear();

			m_topHead = other.m_topHead;
			m_level = other.m_level;
			m_size = other.m_size;

			other.m_topHead = nullptr;
			other.m_level = other.m_size = 0;
		}

		return *this;
	}

	//METHODS & STUFF

	constexpr std::size_t level() const noexcept
	{
		return m_level;
	}

	constexpr std::size_t size() const noexcept
	{
		return m_size;
	}

	constexpr bool empty() const noexcept
	{
		return m_size == 0;
	}

	constexpr bool contains(const ValueType& value) const noexcept
	{
		const Node* predNode = GetPredecessor(value);
		return predNode && predNode->m_right && (predNode->m_right->m_value == value);
	}

	void insert(const ValueType& value)
	{
		Node* predNode = GetPredecessor(value);

		if (predNode && predNode->m_right && (predNode->m_right->m_value == value))
			return;

		std::random_device rd;
		std::uniform_int_distribution<int> dist(0, 1);

		std::size_t currentLevel = 0;
		Node* belowNode = nullptr;

		do
		{
			Node* node = new Node;
			node->m_value = value;
			node->m_below = belowNode;
			node->m_left = predNode;

			if (predNode)
			{
				node->m_right = predNode->m_right;
				predNode->m_right = node;
				predNode = predNode->m_above;
			}

			++currentLevel;
			if (currentLevel > m_level)
			{
				if (m_topHead)
				{
					Node* newTopHead = new Node{
						.m_value = m_topHead->m_value,
						.m_above = nullptr,
						.m_left = nullptr,
						.m_right = node,
						.m_below = m_topHead
					};

					m_topHead->m_above = newTopHead;
					m_topHead = newTopHead;
				}

				m_level = currentLevel;
			}

			if (belowNode)
				belowNode->m_above = node;

			belowNode = node;
		} while (dist(rd));

		if (!m_topHead)
			m_topHead = belowNode;

		++m_size;
	}

	void remove(const ValueType& value)
	{
		Node* predNode = GetPredecessor(value);

		if (!predNode || (predNode->m_right->m_value != value))
			return;

		Node* valueNode = predNode->m_right;
		while (valueNode)
		{
			Node* above = valueNode->m_above;

			if (valueNode->m_left)
				valueNode->m_left->m_right = valueNode->m_right;

			if (valueNode->m_right)
				valueNode->m_right->m_left = valueNode->m_left;

			delete valueNode;
			valueNode = above;
		}

		--m_size;
	}

	void clear()
	{
		Node* node = m_topHead;
		while (node && node->m_below)
			node = node->m_below;

		while (node)
		{
			Node* nextColumn = node->m_right;

			Node* column = node;
			while (column)
			{
				Node* above = column->m_above;
				delete column;
				column = above;
			}

			node = nextColumn;
		}

		m_topHead = nullptr;
		m_size = m_level = 0;
	}

private:

	constexpr Node* GetPredecessor(const ValueType& value) noexcept
	{
		Node* node = m_topHead;

		while (node)
		{
			while (node->m_right && (node->m_right->m_value < value))
				node = node->m_right;

			if (node->m_below)
				node = node->m_below;
			else
				break;
		}

		return node;
	}

	constexpr const Node* GetPredecessor(const ValueType& value) const noexcept
	{
		const Node* node = m_topHead;

		while (node)
		{
			while (node->m_right && (node->m_right->m_value < value))
				node = node->m_right;

			if (node->m_below)
				node = node->m_below;
			else
				break;
		}

		return node;
	}

	Node* m_topHead;
	std::size_t m_level;
	std::size_t m_size;
};