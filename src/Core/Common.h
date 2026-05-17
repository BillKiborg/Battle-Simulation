#pragma once
#include <cstdint>
#include <random>
#include <assert.h>
#include <optional>

namespace Core
{
	using UnitId = uint32_t;

	struct Size
	{
		uint32_t width_;
		uint32_t height_;

		Size(uint32_t width, uint32_t height) :
				width_(width),
				height_(height)
		{}
	};

	struct Position
	{
		uint32_t x_;
		uint32_t y_;

		Position(uint32_t x, uint32_t y) :
				x_(x),
				y_(y)
		{}

		bool operator==(const Position& pos) const
		{
			return this->x_ == pos.x_ && this->y_ == pos.y_;
		}
	};

	template <typename T>
	std::optional<std::reference_wrapper<const T>> GetRandom(const std::vector<T>& vec)
	{
		if (vec.empty())
		{
			return std::nullopt;
		}

		static std::random_device rd;
		static std::mt19937 gen(rd());

		std::uniform_int_distribution<size_t> dist(0, vec.size() - 1);

		return std::cref(vec[dist(gen)]);
	}
}