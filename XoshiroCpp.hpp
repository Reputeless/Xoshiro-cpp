//----------------------------------------------------------------------------------------
//
//	Xoshiro-cpp
//	Xoshiro PRNG wrapper library for C++17 / C++20
//
//	Copyright (C) 2020 Ryo Suzuki <reputeless@gmail.com>
//
//	Permission is hereby granted, free of charge, to any person obtaining a copy
//	of this software and associated documentation files(the "Software"), to deal
//	in the Software without restriction, including without limitation the rights
//	to use, copy, modify, merge, publish, distribute, sublicense, and / or sell
//	copies of the Software, and to permit persons to whom the Software is
//	furnished to do so, subject to the following conditions :
//	
//	The above copyright notice and this permission notice shall be included in
//	all copies or substantial portions of the Software.
//	
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.
//
//----------------------------------------------------------------------------------------

# pragma once
# include <cstdint>
# include <array>
# include <limits>
# include <type_traits>
# if __has_cpp_attribute(nodiscard) >= 201907L
#	define XOSHIROCPP_NODISCARD_CXX20 [[nodiscard]]
# else
#	define XOSHIROCPP_NODISCARD_CXX20
# endif

namespace XoshiroCpp
{
	// A default seed value for the generators
	inline constexpr std::uint64_t DefaultSeed = 1234567890ULL;

	// Converts given uint32 value `i` into a 32-bit floating
	// point value in the range of [0.0f, 1.0f)
	template <class Uint32, std::enable_if_t<std::is_same_v<Uint32, std::uint32_t>>* = nullptr>
	[[nodiscard]]
	inline constexpr float FloatFromBits(Uint32 i) noexcept;

	// Converts given uint64 value `i` into a 64-bit floating
	// point value in the range of [0.0, 1.0)
	template <class Uint64, std::enable_if_t<std::is_same_v<Uint64, std::uint64_t>>* = nullptr>
	[[nodiscard]]
	inline constexpr double DoubleFromBits(Uint64 i) noexcept;

	// SplitMix64
	// Output: 64 bits
	// Period: 2^64
	// Footprint: 8 bytes
	// Original implementation: http://prng.di.unimi.it/splitmix64.c
	class SplitMix64
	{
	public:

		using state_type	= std::uint64_t;	
		using result_type	= std::uint64_t;
		
		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr SplitMix64(state_type state = DefaultSeed) noexcept;

		constexpr result_type operator()() noexcept;

		template <std::size_t N>
		[[nodiscard]]
		constexpr std::array<std::uint64_t, N> generateSeedSequence() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const SplitMix64& lhs, const SplitMix64& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const SplitMix64& lhs, const SplitMix64& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}
	
	private:

		state_type m_state;
	};

	// xoshiro256+
	// Output: 64 bits
	// Period: 2^256 - 1
	// Footprint: 32 bytes
	// Original implementation: http://prng.di.unimi.it/xoshiro256plus.c
	// Version: 1.0
	class Xoshiro256Plus
	{
	public:

		using state_type	= std::array<std::uint64_t, 4>;
		using result_type	= std::uint64_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro256Plus(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro256Plus(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^128 calls to operator(); it can be used to generate 2^128
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^192 calls to next(); it can be used to generate 2^64 starting points,
		// from each of which jump() will generate 2^64 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoshiro256Plus& lhs, const Xoshiro256Plus& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoshiro256Plus& lhs, const Xoshiro256Plus& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoshiro256++
	// Output: 64 bits
	// Period: 2^256 - 1
	// Footprint: 32 bytes
	// Original implementation: http://prng.di.unimi.it/xoshiro256plusplus.c
	// Version: 1.0
	class Xoshiro256PlusPlus
	{
	public:

		using state_type	= std::array<std::uint64_t, 4>;
		using result_type	= std::uint64_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro256PlusPlus(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro256PlusPlus(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^128 calls to next(); it can be used to generate 2^128
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^192 calls to next(); it can be used to generate 2^64 starting points,
		// from each of which jump() will generate 2^64 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoshiro256PlusPlus& lhs, const Xoshiro256PlusPlus& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoshiro256PlusPlus& lhs, const Xoshiro256PlusPlus& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoshiro256**
	// Output: 64 bits
	// Period: 2^256 - 1
	// Footprint: 32 bytes
	// Original implementation: http://prng.di.unimi.it/xoshiro256starstar.c
	// Version: 1.0
	class Xoshiro256StarStar
	{
	public:

		using state_type	= std::array<std::uint64_t, 4>;
		using result_type	= std::uint64_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro256StarStar(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro256StarStar(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^128 calls to next(); it can be used to generate 2^128
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^192 calls to next(); it can be used to generate 2^64 starting points,
		// from each of which jump() will generate 2^64 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoshiro256StarStar& lhs, const Xoshiro256StarStar& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoshiro256StarStar& lhs, const Xoshiro256StarStar& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoroshiro128+
	// Output: 64 bits
	// Period: 2^128 - 1
	// Footprint: 16 bytes
	// Original implementation: http://prng.di.unimi.it/xoroshiro128plus.c
	// Version: 1.0
	class Xoroshiro128Plus
	{
	public:

		using state_type	= std::array<std::uint64_t, 2>;
		using result_type	= std::uint64_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoroshiro128Plus(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoroshiro128Plus(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^64 calls to next(); it can be used to generate 2^64
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^96 calls to next(); it can be used to generate 2^32 starting points,
		// from each of which jump() will generate 2^32 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoroshiro128Plus& lhs, const Xoroshiro128Plus& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoroshiro128Plus& lhs, const Xoroshiro128Plus& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoroshiro128++
	// Output: 64 bits
	// Period: 2^128 - 1
	// Footprint: 16 bytes
	// Original implementation: http://prng.di.unimi.it/xoroshiro128plusplus.c
	// Version: 1.0
	class Xoroshiro128PlusPlus
	{
	public:

		using state_type	= std::array<std::uint64_t, 2>;
		using result_type	= std::uint64_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoroshiro128PlusPlus(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoroshiro128PlusPlus(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^64 calls to next(); it can be used to generate 2^64
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^96 calls to next(); it can be used to generate 2^32 starting points,
		// from each of which jump() will generate 2^32 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoroshiro128PlusPlus& lhs, const Xoroshiro128PlusPlus& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoroshiro128PlusPlus& lhs, const Xoroshiro128PlusPlus& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoroshiro128**
	// Output: 64 bits
	// Period: 2^128 - 1
	// Footprint: 16 bytes
	// Original implementation: http://prng.di.unimi.it/xoroshiro128starstar.c
	// Version: 1.0
	class Xoroshiro128StarStar
	{
	public:

		using state_type	= std::array<std::uint64_t, 2>;
		using result_type	= std::uint64_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoroshiro128StarStar(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoroshiro128StarStar(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^64 calls to next(); it can be used to generate 2^64
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^96 calls to next(); it can be used to generate 2^32 starting points,
		// from each of which jump() will generate 2^32 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoroshiro128StarStar& lhs, const Xoroshiro128StarStar& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoroshiro128StarStar& lhs, const Xoroshiro128StarStar& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoshiro128+
	// Output: 32 bits
	// Period: 2^128 - 1
	// Footprint: 16 bytes
	// Original implementation: http://prng.di.unimi.it/xoshiro128plus.c
	// Version: 1.0
	class Xoshiro128Plus
	{
	public:

		using state_type	= std::array<std::uint32_t, 4>;
		using result_type	= std::uint32_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro128Plus(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro128Plus(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^64 calls to next(); it can be used to generate 2^64
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^96 calls to next(); it can be used to generate 2^32 starting points,
		// from each of which jump() will generate 2^32 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoshiro128Plus& lhs, const Xoshiro128Plus& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoshiro128Plus& lhs, const Xoshiro128Plus& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoshiro128++
	// Output: 32 bits
	// Period: 2^128 - 1
	// Footprint: 16 bytes
	// Original implementation: http://prng.di.unimi.it/xoshiro128plusplus.c
	// Version: 1.0
	class Xoshiro128PlusPlus
	{
	public:

		using state_type	= std::array<std::uint32_t, 4>;
		using result_type	= std::uint32_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro128PlusPlus(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro128PlusPlus(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^64 calls to next(); it can be used to generate 2^64
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^96 calls to next(); it can be used to generate 2^32 starting points,
		// from each of which jump() will generate 2^32 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoshiro128PlusPlus& lhs, const Xoshiro128PlusPlus& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoshiro128PlusPlus& lhs, const Xoshiro128PlusPlus& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};

	// xoshiro128**
	// Output: 32 bits
	// Period: 2^128 - 1
	// Footprint: 16 bytes
	// Original implementation: http://prng.di.unimi.it/xoshiro128starstar.c
	// Version: 1.1
	class Xoshiro128StarStar
	{
	public:

		using state_type	= std::array<std::uint32_t, 4>;
		using result_type	= std::uint32_t;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro128StarStar(std::uint64_t seed = DefaultSeed) noexcept;

		XOSHIROCPP_NODISCARD_CXX20
		explicit constexpr Xoshiro128StarStar(state_type state) noexcept;

		constexpr result_type operator()() noexcept;

		// This is the jump function for the generator. It is equivalent
		// to 2^64 calls to next(); it can be used to generate 2^64
		// non-overlapping subsequences for parallel computations.
		constexpr void jump() noexcept;

		// This is the long-jump function for the generator. It is equivalent to
		// 2^96 calls to next(); it can be used to generate 2^32 starting points,
		// from each of which jump() will generate 2^32 non-overlapping
		// subsequences for parallel distributed computations.
		constexpr void longJump() noexcept;

		[[nodiscard]]
		static constexpr result_type min() noexcept;

		[[nodiscard]]
		static constexpr result_type max() noexcept;

		[[nodiscard]]
		constexpr state_type serialize() const noexcept;

		constexpr void deserialize(state_type state) noexcept;

		[[nodiscard]]
		friend bool operator ==(const Xoshiro128StarStar& lhs, const Xoshiro128StarStar& rhs) noexcept
		{
			return (lhs.m_state == rhs.m_state);
		}

		[[nodiscard]]
		friend bool operator !=(const Xoshiro128StarStar& lhs, const Xoshiro128StarStar& rhs) noexcept
		{
			return (lhs.m_state != rhs.m_state);
		}

	private:

		constexpr void advanceState() noexcept;

		state_type m_state;
	};
}

////////////////////////////////////////////////////////////////

namespace XoshiroCpp
{
	template <class Uint32, std::enable_if_t<std::is_same_v<Uint32, std::uint32_t>>*>
	inline constexpr float FloatFromBits(const Uint32 i) noexcept
	{
		return (i >> 8) * 0x1.0p-24f;
	}

	template <class Uint64, std::enable_if_t<std::is_same_v<Uint64, std::uint64_t>>*>
	inline constexpr double DoubleFromBits(const Uint64 i) noexcept
	{
		return (i >> 11) * 0x1.0p-53;
	}

	namespace detail
	{
		[[nodiscard]]
		static constexpr std::uint64_t RotL(const std::uint64_t x, const int s) noexcept
		{
			return (x << s) | (x >> (64 - s));
		}

		[[nodiscard]]
		static constexpr std::uint32_t RotL(const std::uint32_t x, const int s) noexcept
		{
			return (x << s) | (x >> (32 - s));
		}

		[[nodiscard]]
		static constexpr bool IsConstantEvaluated() noexcept
		{
# if defined(__cpp_lib_is_constant_evaluated)
			return std::is_constant_evaluated();
# elif defined(__has_builtin)
#	if __has_builtin(__builtin_is_constant_evaluated)
			return __builtin_is_constant_evaluated();
#	else
			return true;
#	endif
# elif defined(__GNUC__) && (__GNUC__ >= 9)
			return __builtin_is_constant_evaluated();
# elif defined(_MSC_VER) && (_MSC_VER >= 1925)
			return __builtin_is_constant_evaluated();
# else
			return true;
# endif
		}

		inline constexpr std::array<std::uint64_t, 4> Xoshiro256JumpPoly =
		{
			0x180ec6d33cfd0abaULL, 0xd5a61266f0c9392cULL, 0xa9582618e03fc9aaULL, 0x39abdc4529b1661cULL
		};

		inline constexpr std::array<std::uint64_t, 4> Xoshiro256LongJumpPoly =
		{
			0x76e15d3efefdcbbfULL, 0xc5004e441c522fb3ULL, 0x77710069854ee241ULL, 0x39109bb02acbe635ULL
		};

		inline constexpr std::array<std::uint64_t, 2> Xoroshiro128JumpPoly =
		{
			0xdf900294d8f554a5ULL, 0x170865df4b3201fcULL
		};

		inline constexpr std::array<std::uint64_t, 2> Xoroshiro128LongJumpPoly =
		{
			0xd2a98b26625eee7bULL, 0xdddf9b1090aa7ac1ULL
		};

		inline constexpr std::array<std::uint64_t, 2> Xoroshiro128PlusPlusJumpPoly =
		{
			0x2bd7a6a6e99c2ddcULL, 0x0992ccaf6a6fca05ULL
		};

		inline constexpr std::array<std::uint64_t, 2> Xoroshiro128PlusPlusLongJumpPoly =
		{
			0x360fd5f2cf8d5d99ULL, 0x9c6e6877736c46e3ULL
		};

		inline constexpr std::array<std::uint32_t, 4> Xoshiro128JumpPoly =
		{
			0x8764000bU, 0xf542d2d3U, 0x6fa035c3U, 0x77f2db5bU
		};

		inline constexpr std::array<std::uint32_t, 4> Xoshiro128LongJumpPoly =
		{
			0xb523952eU, 0x0b6f099fU, 0xccf5a0efU, 0x1c580662U
		};

		inline constexpr void AdvanceXoshiro256(std::array<std::uint64_t, 4>& state) noexcept
		{
			const std::uint64_t t = state[1] << 17;
			state[2] ^= state[0];
			state[3] ^= state[1];
			state[1] ^= state[2];
			state[0] ^= state[3];
			state[2] ^= t;
			state[3] = RotL(state[3], 45);
		}

		inline constexpr void AdvanceXoshiro128(std::array<std::uint32_t, 4>& state) noexcept
		{
			const std::uint32_t t = state[1] << 9;
			state[2] ^= state[0];
			state[3] ^= state[1];
			state[1] ^= state[2];
			state[0] ^= state[3];
			state[2] ^= t;
			state[3] = RotL(state[3], 11);
		}

		template <int A, int B, int C>
		inline constexpr void AdvanceXoroshiro128(std::array<std::uint64_t, 2>& state) noexcept
		{
			const std::uint64_t s0 = state[0];
			std::uint64_t s1 = state[1];
			s1 ^= s0;
			state[0] = RotL(s0, A) ^ s1 ^ (s1 << B);
			state[1] = RotL(s1, C);
		}

		template <class State, class AdvanceFn>
		[[nodiscard]]
		inline constexpr State JumpScalar(State state, const State& poly, AdvanceFn advance) noexcept
		{
			using Word = typename State::value_type;
			constexpr std::size_t words = std::tuple_size<State>::value;
			constexpr int bitsPerWord = static_cast<int>(sizeof(Word) * 8);

			State acc{};

			for (const Word jump : poly)
			{
				for (int b = 0; b < bitsPerWord; ++b)
				{
					if (((jump >> b) & Word{ 1 }) != 0)
					{
						for (std::size_t i = 0; i < words; ++i)
						{
							acc[i] ^= state[i];
						}
					}
					advance(state);
				}
			}

			return acc;
		}

		// Precomputed GF(2) jump linear map evaluated 4 bits (one nibble) at a time.
		// Constructed in-place in static storage on first runtime call so there is
		// no large stack allocation, no static startup cost, and no .rodata bloat.
		template <class State, std::size_t NumNibbles>
		struct alignas(64) JumpNibbleTable
		{
			std::array<std::array<State, 16>, NumNibbles> entries;

			template <class AdvanceFn>
			JumpNibbleTable(const State& poly, AdvanceFn advance) noexcept
				: entries()
			{
				using Word = typename State::value_type;
				constexpr std::size_t words = std::tuple_size<State>::value;
				constexpr std::size_t nibblesPerWord = (sizeof(Word) * 8) / 4;

				for (std::size_t w = 0; w < words; ++w)
				{
					for (std::size_t n = 0; n < nibblesPerWord; ++n)
					{
						const std::size_t nibIdx = w * nibblesPerWord + n;
						State cols[4]{};

						for (std::size_t bit = 0; bit < 4; ++bit)
						{
							State basis{};
							basis[w] = static_cast<Word>(Word{ 1 } << (n * 4 + bit));
							cols[bit] = JumpScalar(basis, poly, advance);
						}

						entries[nibIdx][0] = State{};

						for (unsigned v = 1; v < 16; ++v)
						{
							unsigned lsb = 0;
							while (((v >> lsb) & 1U) == 0U)
							{
								++lsb;
							}
							const unsigned prev = v & (v - 1U);
							for (std::size_t i = 0; i < words; ++i)
							{
								entries[nibIdx][v][i] = entries[nibIdx][prev][i] ^ cols[lsb][i];
							}
						}
					}
				}
			}
		};

		template <class State, std::size_t NumNibbles>
		[[nodiscard]]
		inline State ApplyJumpNibbleTable(const State& state, const JumpNibbleTable<State, NumNibbles>& table) noexcept
		{
			using Word = typename State::value_type;
			constexpr std::size_t words = std::tuple_size<State>::value;
			constexpr std::size_t nibblesPerWord = (sizeof(Word) * 8) / 4;

			State acc{};
			const auto* base = table.entries.data();

			for (std::size_t w = 0; w < words; ++w)
			{
				Word v = state[w];

				for (std::size_t n = 0; n < nibblesPerWord; ++n)
				{
					const State& c = base[n][static_cast<std::size_t>(v & Word{ 0xF })];
					v >>= 4;
					for (std::size_t i = 0; i < words; ++i)
					{
						acc[i] ^= c[i];
					}
				}
				base += nibblesPerWord;
			}

			return acc;
		}

		[[nodiscard]]
		inline std::array<std::uint64_t, 4> JumpXoshiro256Runtime(const std::array<std::uint64_t, 4>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint64_t, 4>, 64> table(Xoshiro256JumpPoly, AdvanceXoshiro256);
			return ApplyJumpNibbleTable(state, table);
		}

		[[nodiscard]]
		inline std::array<std::uint64_t, 4> LongJumpXoshiro256Runtime(const std::array<std::uint64_t, 4>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint64_t, 4>, 64> table(Xoshiro256LongJumpPoly, AdvanceXoshiro256);
			return ApplyJumpNibbleTable(state, table);
		}

		[[nodiscard]]
		inline std::array<std::uint64_t, 2> JumpXoroshiro128Runtime(const std::array<std::uint64_t, 2>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint64_t, 2>, 32> table(Xoroshiro128JumpPoly, AdvanceXoroshiro128<24, 16, 37>);
			return ApplyJumpNibbleTable(state, table);
		}

		[[nodiscard]]
		inline std::array<std::uint64_t, 2> LongJumpXoroshiro128Runtime(const std::array<std::uint64_t, 2>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint64_t, 2>, 32> table(Xoroshiro128LongJumpPoly, AdvanceXoroshiro128<24, 16, 37>);
			return ApplyJumpNibbleTable(state, table);
		}

		[[nodiscard]]
		inline std::array<std::uint64_t, 2> JumpXoroshiro128PlusPlusRuntime(const std::array<std::uint64_t, 2>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint64_t, 2>, 32> table(Xoroshiro128PlusPlusJumpPoly, AdvanceXoroshiro128<49, 21, 28>);
			return ApplyJumpNibbleTable(state, table);
		}

		[[nodiscard]]
		inline std::array<std::uint64_t, 2> LongJumpXoroshiro128PlusPlusRuntime(const std::array<std::uint64_t, 2>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint64_t, 2>, 32> table(Xoroshiro128PlusPlusLongJumpPoly, AdvanceXoroshiro128<49, 21, 28>);
			return ApplyJumpNibbleTable(state, table);
		}

		[[nodiscard]]
		inline std::array<std::uint32_t, 4> JumpXoshiro128Runtime(const std::array<std::uint32_t, 4>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint32_t, 4>, 32> table(Xoshiro128JumpPoly, AdvanceXoshiro128);
			return ApplyJumpNibbleTable(state, table);
		}

		[[nodiscard]]
		inline std::array<std::uint32_t, 4> LongJumpXoshiro128Runtime(const std::array<std::uint32_t, 4>& state) noexcept
		{
			static const JumpNibbleTable<std::array<std::uint32_t, 4>, 32> table(Xoshiro128LongJumpPoly, AdvanceXoshiro128);
			return ApplyJumpNibbleTable(state, table);
		}

		inline constexpr void JumpXoshiro256(std::array<std::uint64_t, 4>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = JumpXoshiro256Runtime(state);
				return;
			}
			state = JumpScalar(state, Xoshiro256JumpPoly, AdvanceXoshiro256);
		}

		inline constexpr void LongJumpXoshiro256(std::array<std::uint64_t, 4>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = LongJumpXoshiro256Runtime(state);
				return;
			}
			state = JumpScalar(state, Xoshiro256LongJumpPoly, AdvanceXoshiro256);
		}

		inline constexpr void JumpXoroshiro128(std::array<std::uint64_t, 2>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = JumpXoroshiro128Runtime(state);
				return;
			}
			state = JumpScalar(state, Xoroshiro128JumpPoly, AdvanceXoroshiro128<24, 16, 37>);
		}

		inline constexpr void LongJumpXoroshiro128(std::array<std::uint64_t, 2>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = LongJumpXoroshiro128Runtime(state);
				return;
			}
			state = JumpScalar(state, Xoroshiro128LongJumpPoly, AdvanceXoroshiro128<24, 16, 37>);
		}

		inline constexpr void JumpXoroshiro128PlusPlus(std::array<std::uint64_t, 2>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = JumpXoroshiro128PlusPlusRuntime(state);
				return;
			}
			state = JumpScalar(state, Xoroshiro128PlusPlusJumpPoly, AdvanceXoroshiro128<49, 21, 28>);
		}

		inline constexpr void LongJumpXoroshiro128PlusPlus(std::array<std::uint64_t, 2>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = LongJumpXoroshiro128PlusPlusRuntime(state);
				return;
			}
			state = JumpScalar(state, Xoroshiro128PlusPlusLongJumpPoly, AdvanceXoroshiro128<49, 21, 28>);
		}

		inline constexpr void JumpXoshiro128(std::array<std::uint32_t, 4>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = JumpXoshiro128Runtime(state);
				return;
			}
			state = JumpScalar(state, Xoshiro128JumpPoly, AdvanceXoshiro128);
		}

		inline constexpr void LongJumpXoshiro128(std::array<std::uint32_t, 4>& state) noexcept
		{
			if (!IsConstantEvaluated())
			{
				state = LongJumpXoshiro128Runtime(state);
				return;
			}
			state = JumpScalar(state, Xoshiro128LongJumpPoly, AdvanceXoshiro128);
		}
	}

	////////////////////////////////////////////////////////////////
	//
	//	SplitMix64
	//
	inline constexpr SplitMix64::SplitMix64(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr SplitMix64::result_type SplitMix64::operator()() noexcept
	{
		std::uint64_t z = (m_state += 0x9e3779b97f4a7c15);
		z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
		z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
		return z ^ (z >> 31);
	}

	template <std::size_t N>
	inline constexpr std::array<std::uint64_t, N> SplitMix64::generateSeedSequence() noexcept
	{
		std::array<std::uint64_t, N> seeds = {};

		for (auto& seed : seeds)
		{
			seed = operator()();
		}

		return seeds;
	}

	inline constexpr SplitMix64::result_type SplitMix64::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr SplitMix64::result_type SplitMix64::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr SplitMix64::state_type SplitMix64::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void SplitMix64::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoshiro256+
	//
	inline constexpr Xoshiro256Plus::Xoshiro256Plus(const std::uint64_t seed) noexcept
		: m_state(SplitMix64{ seed }.generateSeedSequence<4>()) {}

	inline constexpr Xoshiro256Plus::Xoshiro256Plus(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoshiro256Plus::result_type Xoshiro256Plus::operator()() noexcept
	{
		const std::uint64_t result = m_state[0] + m_state[3];
		advanceState();
		return result;
	}

	inline constexpr void Xoshiro256Plus::advanceState() noexcept
	{
		detail::AdvanceXoshiro256(m_state);
	}

	inline constexpr void Xoshiro256Plus::jump() noexcept
	{
		detail::JumpXoshiro256(m_state);
	}

	inline constexpr void Xoshiro256Plus::longJump() noexcept
	{
		detail::LongJumpXoshiro256(m_state);
	}

	inline constexpr Xoshiro256Plus::result_type Xoshiro256Plus::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoshiro256Plus::result_type Xoshiro256Plus::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoshiro256Plus::state_type Xoshiro256Plus::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoshiro256Plus::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoshiro256++
	//
	inline constexpr Xoshiro256PlusPlus::Xoshiro256PlusPlus(const std::uint64_t seed) noexcept
		: m_state(SplitMix64{ seed }.generateSeedSequence<4>()) {}

	inline constexpr Xoshiro256PlusPlus::Xoshiro256PlusPlus(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoshiro256PlusPlus::result_type Xoshiro256PlusPlus::operator()() noexcept
	{
		const std::uint64_t result = detail::RotL(m_state[0] + m_state[3], 23) + m_state[0];
		advanceState();
		return result;
	}

	inline constexpr void Xoshiro256PlusPlus::advanceState() noexcept
	{
		detail::AdvanceXoshiro256(m_state);
	}

	inline constexpr void Xoshiro256PlusPlus::jump() noexcept
	{
		detail::JumpXoshiro256(m_state);
	}

	inline constexpr void Xoshiro256PlusPlus::longJump() noexcept
	{
		detail::LongJumpXoshiro256(m_state);
	}

	inline constexpr Xoshiro256PlusPlus::result_type Xoshiro256PlusPlus::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoshiro256PlusPlus::result_type Xoshiro256PlusPlus::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoshiro256PlusPlus::state_type Xoshiro256PlusPlus::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoshiro256PlusPlus::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoshiro256**
	//
	inline constexpr Xoshiro256StarStar::Xoshiro256StarStar(const std::uint64_t seed) noexcept
		: m_state(SplitMix64{ seed }.generateSeedSequence<4>()) {}

	inline constexpr Xoshiro256StarStar::Xoshiro256StarStar(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoshiro256StarStar::result_type Xoshiro256StarStar::operator()() noexcept
	{
		const std::uint64_t result = detail::RotL(m_state[1] * 5, 7) * 9;
		advanceState();
		return result;
	}

	inline constexpr void Xoshiro256StarStar::advanceState() noexcept
	{
		detail::AdvanceXoshiro256(m_state);
	}

	inline constexpr void Xoshiro256StarStar::jump() noexcept
	{
		detail::JumpXoshiro256(m_state);
	}

	inline constexpr void Xoshiro256StarStar::longJump() noexcept
	{
		detail::LongJumpXoshiro256(m_state);
	}

	inline constexpr Xoshiro256StarStar::result_type Xoshiro256StarStar::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoshiro256StarStar::result_type Xoshiro256StarStar::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoshiro256StarStar::state_type Xoshiro256StarStar::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoshiro256StarStar::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoroshiro128+
	//
	inline constexpr Xoroshiro128Plus::Xoroshiro128Plus(const std::uint64_t seed) noexcept
		: m_state(SplitMix64{ seed }.generateSeedSequence<2>()) {}

	inline constexpr Xoroshiro128Plus::Xoroshiro128Plus(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoroshiro128Plus::result_type Xoroshiro128Plus::operator()() noexcept
	{
		const std::uint64_t result = m_state[0] + m_state[1];
		advanceState();
		return result;
	}

	inline constexpr void Xoroshiro128Plus::advanceState() noexcept
	{
		detail::AdvanceXoroshiro128<24, 16, 37>(m_state);
	}

	inline constexpr void Xoroshiro128Plus::jump() noexcept
	{
		detail::JumpXoroshiro128(m_state);
	}

	inline constexpr void Xoroshiro128Plus::longJump() noexcept
	{
		detail::LongJumpXoroshiro128(m_state);
	}

	inline constexpr Xoroshiro128Plus::result_type Xoroshiro128Plus::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoroshiro128Plus::result_type Xoroshiro128Plus::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoroshiro128Plus::state_type Xoroshiro128Plus::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoroshiro128Plus::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoroshiro128++
	//
	inline constexpr Xoroshiro128PlusPlus::Xoroshiro128PlusPlus(const std::uint64_t seed) noexcept
		: m_state(SplitMix64{ seed }.generateSeedSequence<2>()) {}

	inline constexpr Xoroshiro128PlusPlus::Xoroshiro128PlusPlus(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoroshiro128PlusPlus::result_type Xoroshiro128PlusPlus::operator()() noexcept
	{
		const std::uint64_t result = detail::RotL(m_state[0] + m_state[1], 17) + m_state[0];
		advanceState();
		return result;
	}

	inline constexpr void Xoroshiro128PlusPlus::advanceState() noexcept
	{
		detail::AdvanceXoroshiro128<49, 21, 28>(m_state);
	}

	inline constexpr void Xoroshiro128PlusPlus::jump() noexcept
	{
		detail::JumpXoroshiro128PlusPlus(m_state);
	}

	inline constexpr void Xoroshiro128PlusPlus::longJump() noexcept
	{
		detail::LongJumpXoroshiro128PlusPlus(m_state);
	}

	inline constexpr Xoroshiro128PlusPlus::result_type Xoroshiro128PlusPlus::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoroshiro128PlusPlus::result_type Xoroshiro128PlusPlus::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoroshiro128PlusPlus::state_type Xoroshiro128PlusPlus::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoroshiro128PlusPlus::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoroshiro128**
	//
	inline constexpr Xoroshiro128StarStar::Xoroshiro128StarStar(const std::uint64_t seed) noexcept
		: m_state(SplitMix64{ seed }.generateSeedSequence<2>()) {}

	inline constexpr Xoroshiro128StarStar::Xoroshiro128StarStar(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoroshiro128StarStar::result_type Xoroshiro128StarStar::operator()() noexcept
	{
		const std::uint64_t result = detail::RotL(m_state[0] * 5, 7) * 9;
		advanceState();
		return result;
	}

	inline constexpr void Xoroshiro128StarStar::advanceState() noexcept
	{
		detail::AdvanceXoroshiro128<24, 16, 37>(m_state);
	}

	inline constexpr void Xoroshiro128StarStar::jump() noexcept
	{
		detail::JumpXoroshiro128(m_state);
	}

	inline constexpr void Xoroshiro128StarStar::longJump() noexcept
	{
		detail::LongJumpXoroshiro128(m_state);
	}

	inline constexpr Xoroshiro128StarStar::result_type Xoroshiro128StarStar::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoroshiro128StarStar::result_type Xoroshiro128StarStar::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoroshiro128StarStar::state_type Xoroshiro128StarStar::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoroshiro128StarStar::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoshiro128+
	//
	inline constexpr Xoshiro128Plus::Xoshiro128Plus(const std::uint64_t seed) noexcept
		: m_state()
	{
		SplitMix64 splitmix{ seed };

		for (auto& state : m_state)
		{
			state = static_cast<std::uint32_t>(splitmix());
		}
	}

	inline constexpr Xoshiro128Plus::Xoshiro128Plus(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoshiro128Plus::result_type Xoshiro128Plus::operator()() noexcept
	{
		const std::uint32_t result = m_state[0] + m_state[3];
		advanceState();
		return result;
	}

	inline constexpr void Xoshiro128Plus::advanceState() noexcept
	{
		detail::AdvanceXoshiro128(m_state);
	}

	inline constexpr void Xoshiro128Plus::jump() noexcept
	{
		detail::JumpXoshiro128(m_state);
	}

	inline constexpr void Xoshiro128Plus::longJump() noexcept
	{
		detail::LongJumpXoshiro128(m_state);
	}

	inline constexpr Xoshiro128Plus::result_type Xoshiro128Plus::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoshiro128Plus::result_type Xoshiro128Plus::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoshiro128Plus::state_type Xoshiro128Plus::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoshiro128Plus::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoshiro128++
	//
	inline constexpr Xoshiro128PlusPlus::Xoshiro128PlusPlus(const std::uint64_t seed) noexcept
		: m_state()
	{
		SplitMix64 splitmix{ seed };

		for (auto& state : m_state)
		{
			state = static_cast<std::uint32_t>(splitmix());
		}
	}

	inline constexpr Xoshiro128PlusPlus::Xoshiro128PlusPlus(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoshiro128PlusPlus::result_type Xoshiro128PlusPlus::operator()() noexcept
	{
		const std::uint32_t result = detail::RotL(m_state[0] + m_state[3], 7) + m_state[0];
		advanceState();
		return result;
	}

	inline constexpr void Xoshiro128PlusPlus::advanceState() noexcept
	{
		detail::AdvanceXoshiro128(m_state);
	}

	inline constexpr void Xoshiro128PlusPlus::jump() noexcept
	{
		detail::JumpXoshiro128(m_state);
	}

	inline constexpr void Xoshiro128PlusPlus::longJump() noexcept
	{
		detail::LongJumpXoshiro128(m_state);
	}

	inline constexpr Xoshiro128PlusPlus::result_type Xoshiro128PlusPlus::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoshiro128PlusPlus::result_type Xoshiro128PlusPlus::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoshiro128PlusPlus::state_type Xoshiro128PlusPlus::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoshiro128PlusPlus::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}

	////////////////////////////////////////////////////////////////
	//
	//	xoshiro128**
	//
	inline constexpr Xoshiro128StarStar::Xoshiro128StarStar(const std::uint64_t seed) noexcept
		: m_state()
	{
		SplitMix64 splitmix{ seed };

		for (auto& state : m_state)
		{
			state = static_cast<std::uint32_t>(splitmix());
		}
	}

	inline constexpr Xoshiro128StarStar::Xoshiro128StarStar(const state_type state) noexcept
		: m_state(state) {}

	inline constexpr Xoshiro128StarStar::result_type Xoshiro128StarStar::operator()() noexcept
	{
		const std::uint32_t result = detail::RotL(m_state[1] * 5, 7) * 9;
		advanceState();
		return result;
	}

	inline constexpr void Xoshiro128StarStar::advanceState() noexcept
	{
		detail::AdvanceXoshiro128(m_state);
	}

	inline constexpr void Xoshiro128StarStar::jump() noexcept
	{
		detail::JumpXoshiro128(m_state);
	}

	inline constexpr void Xoshiro128StarStar::longJump() noexcept
	{
		detail::LongJumpXoshiro128(m_state);
	}

	inline constexpr Xoshiro128StarStar::result_type Xoshiro128StarStar::min() noexcept
	{
		return std::numeric_limits<result_type>::lowest();
	}

	inline constexpr Xoshiro128StarStar::result_type Xoshiro128StarStar::max() noexcept
	{
		return std::numeric_limits<result_type>::max();
	}

	inline constexpr Xoshiro128StarStar::state_type Xoshiro128StarStar::serialize() const noexcept
	{
		return m_state;
	}

	inline constexpr void Xoshiro128StarStar::deserialize(const state_type state) noexcept
	{
		m_state = state;
	}
}
