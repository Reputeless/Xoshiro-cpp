
# include <array>
# include <cstddef>
# include <cstdint>
# include <iostream>
# include <random>
# include <type_traits>
# include "XoshiroCpp.hpp"

namespace
{
	template <class Engine>
	constexpr typename Engine::state_type ReferenceJump(
		const typename Engine::state_type& initialState,
		const typename Engine::state_type& poly) noexcept
	{
		using Word = typename Engine::state_type::value_type;
		constexpr std::size_t words = std::tuple_size<typename Engine::state_type>::value;
		constexpr int bitsPerWord = static_cast<int>(sizeof(Word) * 8);

		Engine rng(initialState);
		typename Engine::state_type acc{};

		for (const Word j : poly)
		{
			for (int b = 0; b < bitsPerWord; ++b)
			{
				if (j & (Word{ 1 } << b))
				{
					const auto cur = rng.serialize();
					for (std::size_t i = 0; i < words; ++i)
					{
						acc[i] ^= cur[i];
					}
				}
				(void)rng();
			}
		}

		return acc;
	}

	template <class State>
	constexpr bool StatesEqual(const State& lhs, const State& rhs) noexcept
	{
		for (std::size_t i = 0; i < std::tuple_size<State>::value; ++i)
		{
			if (lhs[i] != rhs[i])
			{
				return false;
			}
		}
		return true;
	}

	template <class Engine>
	constexpr bool CheckConstexprEngine(
		const typename Engine::state_type& jumpPoly,
		const typename Engine::state_type& longJumpPoly) noexcept
	{
		Engine a(123456789ULL);
		const auto expectedJump = ReferenceJump<Engine>(a.serialize(), jumpPoly);
		a.jump();
		if (!StatesEqual(a.serialize(), expectedJump))
		{
			return false;
		}

		const auto expectedLongJump = ReferenceJump<Engine>(a.serialize(), longJumpPoly);
		a.longJump();
		if (!StatesEqual(a.serialize(), expectedLongJump))
		{
			return false;
		}

		Engine b(expectedLongJump);
		for (int i = 0; i < 8; ++i)
		{
			if (a() != b())
			{
				return false;
			}
		}
		return true;
	}

	constexpr std::array<std::uint64_t, 4> kXoshiro256Jump =
		{ 0x180ec6d33cfd0abaULL, 0xd5a61266f0c9392cULL, 0xa9582618e03fc9aaULL, 0x39abdc4529b1661cULL };
	constexpr std::array<std::uint64_t, 4> kXoshiro256LongJump =
		{ 0x76e15d3efefdcbbfULL, 0xc5004e441c522fb3ULL, 0x77710069854ee241ULL, 0x39109bb02acbe635ULL };

	constexpr std::array<std::uint64_t, 2> kXoroshiro128Jump =
		{ 0xdf900294d8f554a5ULL, 0x170865df4b3201fcULL };
	constexpr std::array<std::uint64_t, 2> kXoroshiro128LongJump =
		{ 0xd2a98b26625eee7bULL, 0xdddf9b1090aa7ac1ULL };

	constexpr std::array<std::uint64_t, 2> kXoroshiro128PlusPlusJump =
		{ 0x2bd7a6a6e99c2ddcULL, 0x0992ccaf6a6fca05ULL };
	constexpr std::array<std::uint64_t, 2> kXoroshiro128PlusPlusLongJump =
		{ 0x360fd5f2cf8d5d99ULL, 0x9c6e6877736c46e3ULL };

	constexpr std::array<std::uint32_t, 4> kXoshiro128Jump =
		{ 0x8764000bU, 0xf542d2d3U, 0x6fa035c3U, 0x77f2db5bU };
	constexpr std::array<std::uint32_t, 4> kXoshiro128LongJump =
		{ 0xb523952eU, 0x0b6f099fU, 0xccf5a0efU, 0x1c580662U };

	// Compile-time constexpr parity verification for all 9 engines (C++17 & C++20)
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoshiro256Plus>(kXoshiro256Jump, kXoshiro256LongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoshiro256PlusPlus>(kXoshiro256Jump, kXoshiro256LongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoshiro256StarStar>(kXoshiro256Jump, kXoshiro256LongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoroshiro128Plus>(kXoroshiro128Jump, kXoroshiro128LongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoroshiro128PlusPlus>(kXoroshiro128PlusPlusJump, kXoroshiro128PlusPlusLongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoroshiro128StarStar>(kXoroshiro128Jump, kXoroshiro128LongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoshiro128Plus>(kXoshiro128Jump, kXoshiro128LongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoshiro128PlusPlus>(kXoshiro128Jump, kXoshiro128LongJump));
	static_assert(CheckConstexprEngine<XoshiroCpp::Xoshiro128StarStar>(kXoshiro128Jump, kXoshiro128LongJump));

	// Trivial copyability and C++20 URBG concept checks
	template <class Engine>
	constexpr bool CheckTraits() noexcept
	{
		static_assert(std::is_trivially_copyable<Engine>::value);
# if __cplusplus >= 202002L
		static_assert(std::uniform_random_bit_generator<Engine>);
# endif
		return true;
	}

	static_assert(CheckTraits<XoshiroCpp::SplitMix64>());
	static_assert(CheckTraits<XoshiroCpp::Xoshiro256Plus>());
	static_assert(CheckTraits<XoshiroCpp::Xoshiro256PlusPlus>());
	static_assert(CheckTraits<XoshiroCpp::Xoshiro256StarStar>());
	static_assert(CheckTraits<XoshiroCpp::Xoroshiro128Plus>());
	static_assert(CheckTraits<XoshiroCpp::Xoroshiro128PlusPlus>());
	static_assert(CheckTraits<XoshiroCpp::Xoroshiro128StarStar>());
	static_assert(CheckTraits<XoshiroCpp::Xoshiro128Plus>());
	static_assert(CheckTraits<XoshiroCpp::Xoshiro128PlusPlus>());
	static_assert(CheckTraits<XoshiroCpp::Xoshiro128StarStar>());

	template <class Engine>
	bool VerifyState(
		const char* name,
		const typename Engine::state_type& initState,
		const typename Engine::state_type& jumpPoly,
		const typename Engine::state_type& longJumpPoly,
		std::size_t& checks)
	{
		// Single jump + 64-output stream parity
		{
			Engine opt(initState);
			const auto expected = ReferenceJump<Engine>(initState, jumpPoly);
			opt.jump();
			++checks;
			if (opt.serialize() != expected)
			{
				std::cerr << "FAIL: " << name << " jump() state mismatch\n";
				return false;
			}
			Engine ref(expected);
			for (int i = 0; i < 64; ++i)
			{
				++checks;
				if (opt() != ref())
				{
					std::cerr << "FAIL: " << name << " post-jump stream mismatch at " << i << "\n";
					return false;
				}
			}
		}

		// Single longJump + 64-output stream parity
		{
			Engine opt(initState);
			const auto expected = ReferenceJump<Engine>(initState, longJumpPoly);
			opt.longJump();
			++checks;
			if (opt.serialize() != expected)
			{
				std::cerr << "FAIL: " << name << " longJump() state mismatch\n";
				return false;
			}
			Engine ref(expected);
			for (int i = 0; i < 64; ++i)
			{
				++checks;
				if (opt() != ref())
				{
					std::cerr << "FAIL: " << name << " post-longJump stream mismatch at " << i << "\n";
					return false;
				}
			}
		}

		return true;
	}

	template <class Engine>
	bool VerifyEngine(
		const char* name,
		const typename Engine::state_type& jumpPoly,
		const typename Engine::state_type& longJumpPoly,
		std::size_t& checks)
	{
		using State = typename Engine::state_type;
		using Word = typename State::value_type;
		constexpr std::size_t words = std::tuple_size<State>::value;
		constexpr std::size_t wordBits = sizeof(Word) * 8;

		// 1. Zero state, all-ones state, alternating bit patterns
		State zero{};
		State ones{};
		State altA{};
		State alt5{};
		for (std::size_t i = 0; i < words; ++i)
		{
			ones[i] = ~Word{ 0 };
			altA[i] = static_cast<Word>(0xaaaaaaaaaaaaaaaaULL);
			alt5[i] = static_cast<Word>(0x5555555555555555ULL);
		}
		if (!VerifyState<Engine>(name, zero, jumpPoly, longJumpPoly, checks) ||
			!VerifyState<Engine>(name, ones, jumpPoly, longJumpPoly, checks) ||
			!VerifyState<Engine>(name, altA, jumpPoly, longJumpPoly, checks) ||
			!VerifyState<Engine>(name, alt5, jumpPoly, longJumpPoly, checks))
		{
			return false;
		}

		// 2. All single-bit basis states (full basis of GF(2)^N)
		for (std::size_t w = 0; w < words; ++w)
		{
			for (std::size_t b = 0; b < wordBits; ++b)
			{
				State basis{};
				basis[w] = static_cast<Word>(Word{ 1 } << b);
				if (!VerifyState<Engine>(name, basis, jumpPoly, longJumpPoly, checks))
				{
					return false;
				}
			}
		}

		// 3. Diverse 64-bit seeds
		constexpr std::uint64_t seeds[] =
		{
			0ULL,
			1ULL,
			42ULL,
			777ULL,
			12345ULL,
			XoshiroCpp::DefaultSeed,
			0x0123456789abcdefULL,
			0xdeadbeefcafebabeULL,
			0xffffffffffffffffULL
		};
		for (const std::uint64_t seed : seeds)
		{
			Engine seeded(seed);
			if (!VerifyState<Engine>(name, seeded.serialize(), jumpPoly, longJumpPoly, checks))
			{
				return false;
			}
		}

		// 4. Multi-step chained sequence: interleaved jump, longJump, and operator()
		{
			Engine opt(XoshiroCpp::DefaultSeed);
			Engine ref(XoshiroCpp::DefaultSeed);
			for (int step = 0; step < 16; ++step)
			{
				if ((step % 3) == 0)
				{
					opt.jump();
					ref.deserialize(ReferenceJump<Engine>(ref.serialize(), jumpPoly));
				}
				else if ((step % 3) == 1)
				{
					opt.longJump();
					ref.deserialize(ReferenceJump<Engine>(ref.serialize(), longJumpPoly));
				}
				++checks;
				if (opt.serialize() != ref.serialize())
				{
					std::cerr << "FAIL: " << name << " chained step " << step << " state mismatch\n";
					return false;
				}
				for (int k = 0; k < 17; ++k)
				{
					++checks;
					if (opt() != ref())
					{
						std::cerr << "FAIL: " << name << " chained step " << step << " output mismatch\n";
						return false;
					}
				}
			}
		}

		// 5. Runtime vs constexpr parity check
		{
			constexpr auto ctState = []() constexpr noexcept
			{
				Engine e(987654321ULL);
				e.jump();
				e.longJump();
				return e.serialize();
			}();

			Engine rt(987654321ULL);
			rt.jump();
			rt.longJump();
			++checks;
			if (rt.serialize() != ctState)
			{
				std::cerr << "FAIL: " << name << " runtime vs constexpr mismatch\n";
				return false;
			}
		}

		return true;
	}
}

int main()
{
	std::size_t checks = 0;
	bool ok = true;

	ok &= VerifyEngine<XoshiroCpp::Xoshiro256Plus>("Xoshiro256Plus", kXoshiro256Jump, kXoshiro256LongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoshiro256PlusPlus>("Xoshiro256PlusPlus", kXoshiro256Jump, kXoshiro256LongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoshiro256StarStar>("Xoshiro256StarStar", kXoshiro256Jump, kXoshiro256LongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoroshiro128Plus>("Xoroshiro128Plus", kXoroshiro128Jump, kXoroshiro128LongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoroshiro128PlusPlus>("Xoroshiro128PlusPlus", kXoroshiro128PlusPlusJump, kXoroshiro128PlusPlusLongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoroshiro128StarStar>("Xoroshiro128StarStar", kXoroshiro128Jump, kXoroshiro128LongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoshiro128Plus>("Xoshiro128Plus", kXoshiro128Jump, kXoshiro128LongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoshiro128PlusPlus>("Xoshiro128PlusPlus", kXoshiro128Jump, kXoshiro128LongJump, checks);
	ok &= VerifyEngine<XoshiroCpp::Xoshiro128StarStar>("Xoshiro128StarStar", kXoshiro128Jump, kXoshiro128LongJump, checks);

	if (!ok)
	{
		return 1;
	}

	std::cout << "PASS: all 9 engines verified (" << checks << " parity checks, 0 mismatches)\n";
	return 0;
}
