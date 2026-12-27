#include <gtest/gtest.h>

#include <fxdiv.h>

TEST(uint32_t, cases) {
	EXPECT_EQ(UINT32_C(42) / UINT32_C(7),
		fxdiv_quotient_uint32_t(UINT32_C(42),
			fxdiv_init_uint32_t(UINT32_C(7))));
	EXPECT_EQ(UINT32_C(42) / UINT32_C(6),
		fxdiv_quotient_uint32_t(UINT32_C(42),
			fxdiv_init_uint32_t(UINT32_C(6))));
	EXPECT_EQ(UINT32_C(42) / UINT32_C(5),
		fxdiv_quotient_uint32_t(UINT32_C(42),
			fxdiv_init_uint32_t(UINT32_C(5))));
	EXPECT_EQ(UINT32_C(1) / UINT32_C(1),
		fxdiv_quotient_uint32_t(UINT32_C(1),
			fxdiv_init_uint32_t(UINT32_C(1))));
	EXPECT_EQ(UINT32_MAX / UINT32_C(1),
		fxdiv_quotient_uint32_t(UINT32_MAX,
			fxdiv_init_uint32_t(UINT32_C(1))));
	EXPECT_EQ(UINT32_MAX / UINT32_MAX,
		fxdiv_quotient_uint32_t(UINT32_MAX,
			fxdiv_init_uint32_t(UINT32_MAX)));
	EXPECT_EQ((UINT32_MAX - 1) / UINT32_MAX,
		fxdiv_quotient_uint32_t(UINT32_MAX - 1,
			fxdiv_init_uint32_t(UINT32_MAX)));
	EXPECT_EQ(UINT32_MAX / (UINT32_MAX - 1),
		fxdiv_quotient_uint32_t(UINT32_MAX,
			fxdiv_init_uint32_t(UINT32_MAX - 1)));
	EXPECT_EQ(UINT32_C(0) / UINT32_C(1),
		fxdiv_quotient_uint32_t(UINT32_C(0),
			fxdiv_init_uint32_t(UINT32_C(1))));
}

TEST(uint32_t, divide_by_1) {
	const fxdiv_divisor_uint32_t d = fxdiv_init_uint32_t(UINT32_C(1));
	const uint32_t step = UINT32_C(487);
	for (uint32_t n = 0; n <= UINT32_MAX - step + 1; n += step) {
		EXPECT_EQ(n, fxdiv_quotient_uint32_t(n, d));
	}
}

TEST(uint32_t, divide_zero) {
	const uint32_t step = UINT32_C(491);
	for (uint32_t d = 1; d <= UINT32_MAX - step + 1; d += step) {
		EXPECT_EQ(0,
			fxdiv_quotient_uint32_t(0,
				fxdiv_init_uint32_t(d)));
	}
}

TEST(uint32_t, divide_by_n_minus_1) {
	const uint32_t step = UINT32_C(523);
	for (uint32_t n = 3; n <= UINT32_MAX - step + 1; n += step) {
		EXPECT_EQ(UINT32_C(1),
			fxdiv_quotient_uint32_t(n,
				fxdiv_init_uint32_t(n - 1)));
	}
}

TEST(uint32_t, divide_by_power_of_2) {
	const uint32_t step = UINT32_C(25183);
	for (uint32_t p = 0; p < 32; p += 1) {
		const fxdiv_divisor_uint32_t divisor =
			fxdiv_init_uint32_t(UINT32_C(1) << p);
		for (uint32_t n = 0; n <= UINT32_MAX - step + 1; n += step) {
			EXPECT_EQ(n >> p, fxdiv_quotient_uint32_t(n, divisor));
		}
	}
}

TEST(uint32_t, divide_by_power_of_2_plus_1) {
	const uint32_t step = UINT32_C(25183);
	for (uint32_t p = 0; p < 32; p += 1) {
		const uint32_t d = (UINT32_C(1) << p) + UINT32_C(1);
		const fxdiv_divisor_uint32_t divisor = fxdiv_init_uint32_t(d);
		for (uint32_t n = 0; n <= UINT32_MAX - step + 1; n += step) {
			EXPECT_EQ(n / d, fxdiv_quotient_uint32_t(n, divisor));
		}
	}
}

TEST(uint32_t, divide_by_power_of_2_minus_1) {
	const uint32_t step = UINT64_C(25183);
	for (uint32_t p = 0; p < 32; p += 1) {
		const uint32_t d = (UINT32_C(2) << p) - UINT32_C(1);
		const fxdiv_divisor_uint32_t divisor = fxdiv_init_uint32_t(d);
		for (uint32_t n = 0; n <= UINT32_MAX - step + 1; n += step) {
			EXPECT_EQ(n / d, fxdiv_quotient_uint32_t(n, divisor));
		}
	}
}

TEST(uint32_t, match_native) {
	const uint32_t stepD = UINT32_C(821603);
	const uint32_t stepN = UINT32_C(821641);
	for (uint32_t d = UINT32_MAX; d >= stepD; d -= stepD) {
		const fxdiv_divisor_uint32_t divisor = fxdiv_init_uint32_t(d);
		for (uint32_t n = UINT32_MAX; n >= stepN; n -= stepN) {
			EXPECT_EQ(n / d, fxdiv_quotient_uint32_t(n, divisor));
		}
	}
}

TEST(uint64_t, cases) {
	EXPECT_EQ(UINT64_C(42) / UINT64_C(7),
		fxdiv_quotient_uint64_t(UINT64_C(42),
			fxdiv_init_uint64_t(UINT64_C(7))));
	EXPECT_EQ(UINT64_C(42) / UINT64_C(6),
		fxdiv_quotient_uint64_t(UINT64_C(42),
			fxdiv_init_uint64_t(UINT64_C(6))));
	EXPECT_EQ(UINT64_C(42) / UINT64_C(5),
		fxdiv_quotient_uint64_t(UINT64_C(42),
			fxdiv_init_uint64_t(UINT64_C(5))));
	EXPECT_EQ(UINT64_C(1) / UINT64_C(1),
		fxdiv_quotient_uint64_t(UINT64_C(1),
			fxdiv_init_uint64_t(UINT64_C(1))));
	EXPECT_EQ(UINT64_MAX / UINT64_C(1),
		fxdiv_quotient_uint64_t(UINT64_MAX,
			fxdiv_init_uint64_t(UINT64_C(1))));
	EXPECT_EQ(UINT64_MAX / UINT64_MAX,
		fxdiv_quotient_uint64_t(UINT64_MAX,
			fxdiv_init_uint64_t(UINT64_MAX)));
	EXPECT_EQ((UINT64_MAX - 1) / UINT64_MAX,
		fxdiv_quotient_uint64_t(UINT64_MAX - 1,
			fxdiv_init_uint64_t(UINT64_MAX)));
	EXPECT_EQ(UINT64_MAX / (UINT64_MAX - 1),
		fxdiv_quotient_uint64_t(UINT64_MAX,
			fxdiv_init_uint64_t(UINT64_MAX - 1)));
	EXPECT_EQ(UINT64_C(0) / UINT64_C(1),
		fxdiv_quotient_uint64_t(UINT64_C(0),
			fxdiv_init_uint64_t(UINT64_C(1))));
}

TEST(uint64_t, divide_by_1) {
	const fxdiv_divisor_uint64_t d = fxdiv_init_uint64_t(UINT64_C(1));
	const uint64_t step = UINT64_C(2048116998241);
	for (uint64_t n = 0; n <= UINT64_MAX - step + 1; n += step) {
		EXPECT_EQ(n, fxdiv_quotient_uint64_t(n, d));
	}
}

TEST(uint64_t, divide_zero) {
	const uint64_t step = UINT64_C(8624419641811);
	for (uint64_t d = 1; d <= UINT64_MAX - step + 1; d += step) {
		EXPECT_EQ(0,
			fxdiv_quotient_uint64_t(0,
				fxdiv_init_uint64_t(d)));
	}
}

TEST(uint64_t, divide_by_n_minus_1) {
	const uint64_t step = UINT64_C(8624419641833);
	for (uint64_t n = 3; n <= UINT64_MAX - step + 1; n += step) {
		EXPECT_EQ(UINT64_C(1),
			fxdiv_quotient_uint64_t(n,
				fxdiv_init_uint64_t(n - 1)));
	}
}

TEST(uint64_t, divide_by_power_of_2) {
	const uint64_t step = UINT64_C(93400375993241);
	for (uint32_t p = 0; p < 64; p += 1) {
		const fxdiv_divisor_uint64_t divisor =
			fxdiv_init_uint64_t(UINT64_C(1) << p);
		for (uint64_t n = 0; n <= UINT64_MAX - step + 1; n += step) {
			EXPECT_EQ(n >> p, fxdiv_quotient_uint64_t(n, divisor));
		}
	}
}

TEST(uint64_t, divide_by_power_of_2_plus_1) {
	const uint64_t step = UINT64_C(93400375993241);
	for (uint32_t p = 0; p < 64; p += 1) {
		const uint64_t d = (UINT64_C(1) << p) + UINT64_C(1);
		const fxdiv_divisor_uint64_t divisor = fxdiv_init_uint64_t(d);
		for (uint64_t n = 0; n <= UINT64_MAX - step + 1; n += step) {
			EXPECT_EQ(n / d, fxdiv_quotient_uint64_t(n, divisor));
		}
	}
}

TEST(uint64_t, divide_by_power_of_2_minus_1) {
	const uint64_t step = UINT64_C(93400375993241);
	for (uint32_t p = 0; p < 64; p += 1) {
		const uint64_t d = (UINT64_C(2) << p) - UINT64_C(1);
		const fxdiv_divisor_uint64_t divisor = fxdiv_init_uint64_t(d);
		for (uint64_t n = 0; n <= UINT64_MAX - step + 1; n += step) {
			EXPECT_EQ(n / d, fxdiv_quotient_uint64_t(n, divisor));
		}
	}
}

TEST(uint64_t, match_native) {
	const uint64_t stepD = UINT64_C(7093600525704701);
	const uint64_t stepN = UINT64_C(7093600525704677);
	for (uint64_t d = UINT64_MAX; d >= stepD; d -= stepD) {
		const fxdiv_divisor_uint64_t divisor = fxdiv_init_uint64_t(d);
		for (uint64_t n = UINT64_MAX; n >= stepN; n -= stepN) {
			EXPECT_EQ(n / d, fxdiv_quotient_uint64_t(n, divisor));
		}
	}
}

namespace {

static fxdiv_divisor_uint64_t reference_init_uint64_t(uint64_t d) {
	fxdiv_divisor_uint64_t ref = { d, 0, 0, 0 };
	if (d == 1) {
		ref.m = UINT64_C(1);
		ref.s1 = 0;
		ref.s2 = 0;
		return ref;
	}
	uint32_t l_minus_1 = 0;
	uint64_t t = d - 1;
	while ((t >>= 1) != 0) {
		l_minus_1 += 1;
	}
	uint32_t nlz_d = 0;
	uint64_t dn = d;
	while ((dn & (UINT64_C(1) << 63)) == 0) {
		dn <<= 1;
		nlz_d += 1;
	}
	uint64_t u_hi = ((UINT64_C(2) << l_minus_1) - d) << nlz_d;
	const uint64_t d_hi = (uint32_t) (dn >> 32);
	const uint32_t d_lo = (uint32_t) dn;

	uint64_t q1 = u_hi / d_hi;
	uint64_t r1 = u_hi - q1 * d_hi;
	while ((q1 >> 32) != 0 || ((uint64_t) (uint32_t) q1 * (uint64_t) d_lo) > (r1 << 32)) {
		q1 -= 1;
		r1 += d_hi;
		if ((r1 >> 32) != 0) {
			break;
		}
	}
	u_hi = (u_hi << 32) - q1 * dn;

	uint64_t q0 = u_hi / d_hi;
	uint64_t r0 = u_hi - q0 * d_hi;
	while ((q0 >> 32) != 0 || ((uint64_t) (uint32_t) q0 * (uint64_t) d_lo) > (r0 << 32)) {
		q0 -= 1;
		r0 += d_hi;
		if ((r0 >> 32) != 0) {
			break;
		}
	}
	ref.m = ((q1 << 32) | (uint32_t) q0) + UINT64_C(1);
	ref.s1 = 1;
	ref.s2 = (uint8_t) l_minus_1;
	return ref;
}

static uint64_t splitmix64_next(uint64_t& state) {
	uint64_t z = (state += UINT64_C(0x9E3779B97F4A7C15));
	z = (z ^ (z >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
	z = (z ^ (z >> 27)) * UINT64_C(0x94D049BB133111EB);
	return z ^ (z >> 31);
}

static void verify_uint64_divisor(uint64_t d, uint64_t& rng) {
	const fxdiv_divisor_uint64_t actual = fxdiv_init_uint64_t(d);
	const fxdiv_divisor_uint64_t expected = reference_init_uint64_t(d);
	ASSERT_EQ(expected.value, actual.value) << "d=" << d;
	ASSERT_EQ(expected.m, actual.m) << "d=" << d;
	ASSERT_EQ(expected.s1, actual.s1) << "d=" << d;
	ASSERT_EQ(expected.s2, actual.s2) << "d=" << d;

	const uint64_t dividends[] = {
		UINT64_C(0),
		UINT64_C(1),
		d - UINT64_C(1),
		d,
		d < UINT64_MAX ? d + UINT64_C(1) : UINT64_MAX,
		UINT64_MAX - UINT64_C(1),
		UINT64_MAX,
		splitmix64_next(rng),
		splitmix64_next(rng),
	};
	for (uint64_t n : dividends) {
		const fxdiv_result_uint64_t qr = fxdiv_divide_uint64_t(n, actual);
		EXPECT_EQ(n / d, qr.quotient) << "n=" << n << " d=" << d;
		EXPECT_EQ(n % d, qr.remainder) << "n=" << n << " d=" << d;
		EXPECT_EQ(n % d, fxdiv_remainder_uint64_t(n, actual)) << "n=" << n << " d=" << d;
	}
}

} // namespace

TEST(uint64_t, init_fields_and_boundaries) {
	uint64_t rng = UINT64_C(0xD1B54A32D192ED03);

	for (uint64_t d = 1; d <= 4096; d += 1) {
		verify_uint64_divisor(d, rng);
	}

	const uint64_t edge_divisors[] = {
		UINT64_C(0xFFFFFFFE),
		UINT64_C(0xFFFFFFFF),
		UINT64_C(0x100000000),
		UINT64_C(0x100000001),
		UINT64_C(0x8000000000000001),
		UINT64_C(0x80000000FFFFFFFF),
		UINT64_C(0x8000000100000001),
		UINT64_C(0x80000001FFFFFFFF),
		UINT64_C(0xFFFFFFFF00000001),
		UINT64_MAX - UINT64_C(2),
		UINT64_MAX - UINT64_C(1),
		UINT64_MAX,
	};
	for (uint64_t d : edge_divisors) {
		verify_uint64_divisor(d, rng);
	}

	for (uint32_t k = 0; k < 64; k += 1) {
		const uint64_t pow2 = UINT64_C(1) << k;
		verify_uint64_divisor(pow2, rng);
		if (pow2 > UINT64_C(1)) {
			verify_uint64_divisor(pow2 - UINT64_C(1), rng);
		}
		if (pow2 > UINT64_C(2)) {
			verify_uint64_divisor(pow2 - UINT64_C(2), rng);
		}
		if (pow2 < UINT64_MAX) {
			verify_uint64_divisor(pow2 + UINT64_C(1), rng);
		}
		if (pow2 < UINT64_MAX - UINT64_C(1)) {
			verify_uint64_divisor(pow2 + UINT64_C(2), rng);
		}
	}

	for (int i = 0; i < 8192; i += 1) {
		uint64_t d = splitmix64_next(rng) >> (i & 63);
		if (d == 0) {
			d = 1;
		}
		verify_uint64_divisor(d, rng);
	}

	/* Verify compile-time constant divisors match runtime reference. */
	const fxdiv_divisor_uint64_t const_cases[] = {
		fxdiv_init_uint64_t(UINT64_C(1)),
		fxdiv_init_uint64_t(UINT64_C(2)),
		fxdiv_init_uint64_t(UINT64_C(7)),
		fxdiv_init_uint64_t(UINT64_C(4294967311)),
		fxdiv_init_uint64_t(UINT64_C(1) << 63),
		fxdiv_init_uint64_t((UINT64_C(1) << 63) + UINT64_C(1)),
		fxdiv_init_uint64_t(UINT64_C(0x80000001FFFFFFFF)),
		fxdiv_init_uint64_t(UINT64_MAX),
	};
	for (const fxdiv_divisor_uint64_t& actual : const_cases) {
		const fxdiv_divisor_uint64_t expected = reference_init_uint64_t(actual.value);
		EXPECT_EQ(expected.m, actual.m) << "const d=" << actual.value;
		EXPECT_EQ(expected.s1, actual.s1) << "const d=" << actual.value;
		EXPECT_EQ(expected.s2, actual.s2) << "const d=" << actual.value;
	}
}

TEST(size_t, cases) {
	EXPECT_EQ(42 / 7,
		fxdiv_quotient_size_t(42,
			fxdiv_init_size_t(7)));
	EXPECT_EQ(42 / 6,
		fxdiv_quotient_size_t(42,
			fxdiv_init_size_t(6)));
	EXPECT_EQ(42 / 5,
		fxdiv_quotient_size_t(42,
			fxdiv_init_size_t(5)));
	EXPECT_EQ(1 / 1,
		fxdiv_quotient_size_t(1,
			fxdiv_init_size_t(1)));
	EXPECT_EQ(SIZE_MAX / 1,
		fxdiv_quotient_size_t(SIZE_MAX,
			fxdiv_init_size_t(1)));
	EXPECT_EQ(SIZE_MAX / SIZE_MAX,
		fxdiv_quotient_size_t(SIZE_MAX,
			fxdiv_init_size_t(SIZE_MAX)));
	EXPECT_EQ((SIZE_MAX - 1) / SIZE_MAX,
		fxdiv_quotient_size_t(SIZE_MAX - 1,
			fxdiv_init_size_t(SIZE_MAX)));
	EXPECT_EQ(SIZE_MAX / (SIZE_MAX - 1),
		fxdiv_quotient_size_t(SIZE_MAX,
			fxdiv_init_size_t(SIZE_MAX - 1)));
	EXPECT_EQ(0 / 1,
		fxdiv_quotient_size_t(0,
			fxdiv_init_size_t(1)));
}
