/*
	This file is part of hyperion.

	hyperion is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	hyperion is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with hyperion.  If not, see <http://www.gnu.org/licenses/>.
*/
/**
 * Unit tests for FunctionSelector.
 */

#include <libhyputil/FunctionSelector.h>

#include <boost/test/unit_test.hpp>

#include <cstdint>
#include <sstream>


namespace hyperion::util::test
{

BOOST_AUTO_TEST_SUITE(FunctionSelectorTest)

BOOST_AUTO_TEST_CASE(conversions)
{
	// The selector is the first four bytes of the Keccak-512 hash of the signature.
	BOOST_CHECK_EQUAL(
		util::selectorFromSignatureH32("test()"),
		util::FixedHash<4>(0x8f76dc2f)
	);
	BOOST_CHECK_EQUAL(
		util::selectorFromSignatureU32("test()"),
		0x8f76dc2f
	);
	BOOST_CHECK_EQUAL(
		util::selectorFromSignatureU256("test()"),
		u256("0x8f76dc2f00000000000000000000000000000000000000000000000000000000")
	);
}

BOOST_AUTO_TEST_CASE(event_selector)
{
	// The event selector is the whole Keccak-512 hash of the signature, and the function selector
	// of the same signature is its first four bytes.
	BOOST_CHECK_EQUAL(
		util::eventSelectorFromSignature("test()"),
		util::h512(
			"0x8f76dc2fa56d24c9b7048265576769647185fd5e2a3b3d369c582b77b909e2ac"
			"e07a56715679e92ddefc8ae3bcf21f7bc2c0f17a1d9c78a79e50b1e84e2c8b03"
		)
	);
	BOOST_CHECK_EQUAL(
		util::FixedHash<4>(util::eventSelectorFromSignature("test()"), util::FixedHash<4>::AlignLeft),
		util::selectorFromSignatureH32("test()")
	);
}

BOOST_AUTO_TEST_SUITE_END()

}
