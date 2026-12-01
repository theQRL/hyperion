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
// SPDX-License-Identifier: GPL-3.0

#include <test/libhyperion/HyperionExecutionFramework.h>
#include <test/Common.h>
#include <test/QRVMHost.h>

#include <libhyputil/CommonIO.h>
#include <libhyputil/JSON.h>

#include <algorithm>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace hyperion::test
{
using util::fromHex;
using util::h512;

// Fixed vectors generated with cyyber/go-qrl crypto.CreateAddress at
// d4f0d2effde840d4a2c59637d353ef2d72a1b6aa and crypto.CreateAddress2 at
// 1b8d476b2234dfe11327e2015951b306124245a6, where the hash of the init code is a Keccak-512 hash.
// The sender contains bytes 0x01 through 0x40.
BOOST_FIXTURE_TEST_SUITE(QRVMHostTest, frontend::test::HyperionExecutionFramework)

BOOST_AUTO_TEST_CASE(create_address_vectors)
{
	qrvmc_message message{};
	message.kind = QRVMC_CREATE;
	message.depth = 1;
	message.gas = 1000000;
	for (size_t i = 0; i < sizeof(message.sender.bytes); ++i)
		message.sender.bytes[i] = static_cast<uint8_t>(i + 1);
	bytes const initcode{0x00};
	message.input_data = initcode.data();
	message.input_size = initcode.size();
	std::vector<std::pair<uint64_t, h512>> const cases{
		{0ULL, h512(
			"362736a70b3e3ac6e7310f70e3dabefd37561d7b8f9d8961b6eddf754fb78929"
			"27300dcd6b16f3c03302732e9e7846576e346c3f182af3bb16a0d44a3e19897e"
		)},
		{1ULL, h512(
			"254934f7f4e6a6ef0abf358f03bab03ed070836d3073fa692e06ef76193525bd"
			"82af11f683a3f2d22564ddc9649fd693d9f59b59cc3c532471633b3cc9e6d146"
		)},
		{2ULL, h512(
			"05c9f684435c19f25a9a88ba5e6329873fcac473b34e4459f97fab4df373cf7d"
			"0a6865bb00696cf44040c08e1c5dc961ee80d01b8a4de30a05ecbf8710420282"
		)},
		{3ULL, h512(
			"b6b7eb796a0942f16e4d46ac172ce807874b9d51bb7d0aef5c24bf2a78071d3b"
			"2fa52ec1279092c903afff832333ea19176cf80bb9db4fc4047217c3b9817ba5"
		)},
		{127ULL, h512(
			"d9aecabb215bf9b27da32e96f98d81013df68848ece40c2c02665a1dac4bcb39"
			"dc38dcbf1735984c1f4ef2fdd3199d1958a48f76583cc5aa2b1ae0e0a9d479f4"
		)},
		{128ULL, h512(
			"f437aded0f0ed8b7e6b11415666d00b765d32dd0fa3da5c4e4827108915af0f9"
			"655c01453f2c0fec4c637aafb030d09be5f5bee34b1e18a6408d60e48883b82b"
		)},
		{255ULL, h512(
			"19cf39fadbd48a5cfdb7b0e65f057f7b55d725bfb397e177ae5670de727335d9"
			"ad9be2522fef6c69f7501b75016a99fea2c124a2f4976d85f01e607fc1aed20b"
		)},
		{256ULL, h512(
			"3deca8a0dabc39dc14b8f2c888b4b26432399be5720fce44b3626ebdc8f48f07"
			"83888b9f1d2925b724b838638c3741f387f3b8d54135af5de6928f2994ed2bbb"
		)},
		{65535ULL, h512(
			"7cd4a479e2e59acd3772370d9ada07a0c0fbba7d6374f38e8dad90202b8ca767"
			"cf6386a37d8b7b73ea6d88f6036f3882b701a8c9a6749fb6955b02884b96d6de"
		)},
		{65536ULL, h512(
			"f23f410432c7979934b4b0268bd401832916194cd1b0ea74c5ab0f93a26194fa"
			"e0ce655a3949341f832f8e7bd30d8741547b351cee79c1d676039752746c270a"
		)},
		{4294967296ULL, h512(
			"2a8200aa431c5ae269fb5a4517dce44d8142346a53f4dbb1222f015fa160779a"
			"a8d599dd5b536f86bf2fea0eda4af1c3d9de5e2ba1ae97292d1600616478153a"
		)},
		{18446744073709551614ULL, h512(
			"5d659d151a4484129569d25b67502b2b68a6380b70af07d2c9b4c7515ada87cc"
			"b0d6feedab9dc5b9bb997d4aea52010bf0c41c5c70da86baeb0372695946af43"
		)},
	};
	for (auto const& [nonce, expected]: cases)
		BOOST_TEST_CONTEXT("nonce " << nonce)
		{
			m_qrvmcHost->reset();
			m_qrvmcHost->accounts[message.sender].nonce = nonce;
			auto const result = m_qrvmcHost->call(message);
			BOOST_REQUIRE_EQUAL(result.status_code, QRVMC_SUCCESS);
			BOOST_CHECK_EQUAL(QRVMHost::convertFromQRVMC(result.create_address), expected);
			BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, nonce + 1);
			BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(result.create_address).nonce, 1);
		}
}

BOOST_AUTO_TEST_CASE(create2_address_vectors)
{
	struct TestCase
	{
		bytes salt;
		bytes initcode;
		h512 expected;
	};
	std::vector<TestCase> const cases{
		{fromHex(
			"0000000000000000000000000000000000000000000000000000000000000000"
			"0000000000000000000000000000000000000000000000000000000000000000"
		), fromHex(""), h512(
			"eefb6e874c3ce85df7311a828a8c785cbf7062955022ed50d150bf9aadb2798d"
			"682d54a4856c99148aeaa0dc8d887f899fa01f9ebe253d918fd33b569b2208a2"
		)},
		{fromHex(
			"8000000000000000000000000000000000000000000000000000000000000012"
			"34000000000000000000000000000000000000000000000000000000000000ff"
		), fromHex("60016000f3"), h512(
			"ae75cd6a2841a898854f40c4c793e256fd8a8a6c44e79d612b1c250a23766507"
			"138dca8df862d05ae8ffa9495975eca9f9bf206c2d43674121cf1ed082fb1c66"
		)},
		{fromHex(
			"0000000000000000000000000000000000000000000000000000000000000012"
			"34000000000000000000000000000000000000000000000000000000000000ff"
		), fromHex("60016000f3"), h512(
			"44a4a4af54b528ee6a28ff65667bd4f2744ffb9a0cbc4fdf5d3285ac6c77fa60"
			"053d05c6ca8ea56eeaa3497cd9eff9ff1d4cf2b4d591deff8d831f5aec7e8d6b"
		)},
	};
	for (auto const& test: cases)
	{
		m_qrvmcHost->reset();
		qrvmc_message message{};
		message.kind = QRVMC_CREATE2;
		message.depth = 1;
		message.gas = 1000000;
		for (size_t i = 0; i < sizeof(message.sender.bytes); ++i)
		{
			message.sender.bytes[i] = static_cast<uint8_t>(i + 1);
			message.create2_salt.bytes[i] = test.salt[i];
		}
		uint8_t const emptyInput = 0;
		message.input_data = test.initcode.empty() ? &emptyInput : test.initcode.data();
		message.input_size = test.initcode.size();
		auto const result = m_qrvmcHost->call(message);
		BOOST_REQUIRE_EQUAL(result.status_code, QRVMC_SUCCESS);
		BOOST_CHECK_EQUAL(QRVMHost::convertFromQRVMC(result.create_address), test.expected);
		BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, 1);
		BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(result.create_address).nonce, 1);
	}
}

BOOST_AUTO_TEST_CASE(creation_nonce_sequence)
{
	qrvmc_message message{};
	message.kind = QRVMC_CREATE2;
	message.depth = 1;
	message.gas = 1000000;
	for (size_t i = 0; i < sizeof(message.sender.bytes); ++i)
		message.sender.bytes[i] = static_cast<uint8_t>(i + 1);
	bytes const initcode{0x60, 0x01, 0x60, 0x00, 0xf3};
	message.input_data = initcode.data();
	message.input_size = initcode.size();
	BOOST_REQUIRE_EQUAL(m_qrvmcHost->call(message).status_code, QRVMC_SUCCESS);
	BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, 1);

	// A collision consumes a nonce, as does a constructor that reverts.
	BOOST_CHECK_EQUAL(m_qrvmcHost->call(message).status_code, QRVMC_OUT_OF_GAS);
	BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, 2);
	bytes const revertingInitcode{0x60, 0x00, 0x60, 0x00, 0xfd};
	message.kind = QRVMC_CREATE;
	message.input_data = revertingInitcode.data();
	message.input_size = revertingInitcode.size();
	BOOST_CHECK_EQUAL(m_qrvmcHost->call(message).status_code, QRVMC_REVERT);
	BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, 3);

	message.input_data = initcode.data();
	message.input_size = initcode.size();
	auto const result = m_qrvmcHost->call(message);
	BOOST_REQUIRE_EQUAL(result.status_code, QRVMC_SUCCESS);
	BOOST_CHECK_EQUAL(QRVMHost::convertFromQRVMC(result.create_address), h512(
		"b6b7eb796a0942f16e4d46ac172ce807874b9d51bb7d0aef5c24bf2a78071d3b"
		"2fa52ec1279092c903afff832333ea19176cf80bb9db4fc4047217c3b9817ba5"
	));
	BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, 4);

	// Rejected attempts do not consume a nonce or wrap the uint64 nonce counter.
	message.value = qrvmc::uint512be{1};
	BOOST_CHECK_EQUAL(m_qrvmcHost->call(message).status_code, QRVMC_INSUFFICIENT_BALANCE);
	BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, 4);
	message.value = {};
	m_qrvmcHost->accounts[message.sender].nonce = std::numeric_limits<uint64_t>::max();
	BOOST_CHECK_EQUAL(m_qrvmcHost->call(message).status_code, QRVMC_FAILURE);
	BOOST_CHECK_EQUAL(m_qrvmcHost->accounts.at(message.sender).nonce, std::numeric_limits<uint64_t>::max());
}

namespace
{

/// Runs every vector in go-qrl's `core/vm/testdata/precompiles/<_file>` format, copied to
/// `test/precompiles/`, through the precompile at @a _address and checks output and gas.
void checkGoQrlPrecompileVectors(QRVMHost& _host, uint8_t _address, std::string const& _file)
{
	boost::filesystem::path const path = CommonOptions::get().testPath / "precompiles" / _file;
	Json::Value vectors;
	std::string errors;
	BOOST_REQUIRE_MESSAGE(util::jsonParseStrict(util::readFileAsString(path), vectors, &errors), errors);
	BOOST_REQUIRE(vectors.isArray() && !vectors.empty());
	for (auto const& vector: vectors)
	{
		std::string const name = vector["Name"].asString();
		bytes const input = fromHex(vector["Input"].asString());
		qrvmc_message message{};
		message.kind = QRVMC_CALL;
		message.recipient.bytes[sizeof(message.recipient.bytes) - 1] = _address;
		message.code_address = message.recipient;
		message.input_data = input.data();
		message.input_size = input.size();
		message.gas = 100000000;
		qrvmc::Result const result = _host.call(message);
		BOOST_CHECK_MESSAGE(result.status_code == QRVMC_SUCCESS, name + ": call failed");
		BOOST_CHECK_MESSAGE(
			util::toHex(bytes(result.output_data, result.output_data + result.output_size)) == vector["Expected"].asString(),
			name + ": wrong output"
		);
		BOOST_CHECK_MESSAGE(
			message.gas - result.gas_left == vector["Gas"].asInt64(),
			name + ": used " + std::to_string(message.gas - result.gas_left) + " gas instead of " + vector["Gas"].asString()
		);
	}
}

}

BOOST_AUTO_TEST_CASE(go_qrl_depositroot_vectors)
{
	checkGoQrlPrecompileVectors(*m_qrvmcHost, 1, "depositroot.json");
}

BOOST_AUTO_TEST_CASE(go_qrl_mldsa87verify_vectors)
{
	checkGoQrlPrecompileVectors(*m_qrvmcHost, 3, "mldsa87_verify.json");
}

BOOST_AUTO_TEST_CASE(go_qrl_modexp_vectors)
{
	checkGoQrlPrecompileVectors(*m_qrvmcHost, 5, "modexp.json");
}

BOOST_AUTO_TEST_CASE(go_qrl_shake256_vectors)
{
	checkGoQrlPrecompileVectors(*m_qrvmcHost, 6, "shake256.json");
}

BOOST_AUTO_TEST_CASE(go_qrl_xmssverify_vectors)
{
	checkGoQrlPrecompileVectors(*m_qrvmcHost, 7, "xmss_verify.json");
}

namespace
{

/// Runs the code `PUSH1 <_address> BALANCE` in a new transaction and returns the gas it uses:
/// 3 for the push and the cost of the access to the account at @a _address.
int64_t gasOfBalanceOf(QRVMHost& _host, uint8_t _address)
{
	qrvmc_message message{};
	message.kind = QRVMC_CALL;
	// Not the outermost call, which the host also charges the intrinsic gas of a transaction.
	message.depth = 1;
	// The sender and the recipient are warm in their own transaction: keep them away from the
	// addresses under test.
	message.sender.bytes[0] = 0x5e;
	message.recipient.bytes[0] = 0xc0;
	message.code_address = message.recipient;
	message.gas = 100000;
	_host.accounts[message.recipient].code = qrvmc::bytes{0x60, _address, 0x31};
	// A new block starts a new transaction, in which no account has been accessed yet.
	_host.newBlock();
	qrvmc::Result const result = _host.call(message);
	BOOST_REQUIRE_EQUAL(result.status_code, QRVMC_SUCCESS);
	return message.gas - result.gas_left;
}

}

BOOST_AUTO_TEST_CASE(only_precompile_addresses_are_always_warm)
{
	// go-qrl has the addresses of its precompiles (vm.ActivePrecompiles: 0x01 to 0x07) in the
	// access list of every transaction. The first access in a transaction to any other address
	// that is not the transaction's own is cold, which costs 2500 gas more (EIP-2929).
	int64_t const pushGas = 3;
	int64_t const warmAccessGas = 100;
	int64_t const coldAccessGas = 2600;

	for (uint8_t address = 1; address <= 7; ++address)
		BOOST_TEST_CONTEXT("address " << unsigned(address))
		{
			m_qrvmcHost->newBlock();
			BOOST_CHECK_EQUAL(m_qrvmcHost->access_account(qrvmc::address{address}), QRVMC_ACCESS_WARM);
			BOOST_CHECK_EQUAL(gasOfBalanceOf(*m_qrvmcHost, address), pushGas + warmAccessGas);
		}

	std::vector<uint8_t> const notPrecompiles{0, 8, 9, 10, 255};
	for (uint8_t address: notPrecompiles)
		BOOST_TEST_CONTEXT("address " << unsigned(address))
		{
			m_qrvmcHost->newBlock();
			BOOST_CHECK_EQUAL(m_qrvmcHost->access_account(qrvmc::address{address}), QRVMC_ACCESS_COLD);
			BOOST_CHECK_EQUAL(m_qrvmcHost->access_account(qrvmc::address{address}), QRVMC_ACCESS_WARM);
			BOOST_CHECK_EQUAL(gasOfBalanceOf(*m_qrvmcHost, address), pushGas + coldAccessGas);
		}
}

namespace
{

/// Calls the modexp precompile with only its three length fields as input, so that the base,
/// the exponent and the modulus read as zero.
qrvmc::Result callModExpWithLengths(
	QRVMHost& _host,
	u256 const& _baseLength,
	u256 const& _exponentLength,
	u256 const& _modulusLength,
	int64_t _gas
)
{
	bytes const input = toBigEndian(_baseLength) + toBigEndian(_exponentLength) + toBigEndian(_modulusLength);
	qrvmc_message message{};
	message.kind = QRVMC_CALL;
	message.recipient.bytes[sizeof(message.recipient.bytes) - 1] = 5;
	message.code_address = message.recipient;
	message.input_data = input.data();
	message.input_size = input.size();
	message.gas = _gas;
	return _host.call(message);
}

}

BOOST_AUTO_TEST_CASE(modexp_zero_base_and_modulus_lengths)
{
	// go-qrl's bigModExp returns empty output when the base and modulus lengths are zero,
	// whatever the exponent length up to the limit of 1024 bytes. The exponent length still
	// sets the price: the minimum of 500 gas up to 32 bytes, and a multiplication complexity of
	// 16 times 16 iterations for each further byte beyond that.
	int64_t const gas = 1000000;
	std::vector<std::pair<unsigned, int64_t>> const cases{
		{0, 500},
		{32, 500},
		{33, 500},
		{64, 16 * 16 * (64 - 32)},
		{1024, 16 * 16 * (1024 - 32)}
	};
	for (auto const& [exponentLength, gasUsed]: cases)
	{
		qrvmc::Result const result = callModExpWithLengths(*m_qrvmcHost, 0, exponentLength, 0, gas);
		BOOST_TEST_CONTEXT("exponent length " << exponentLength)
		{
			BOOST_CHECK_EQUAL(result.status_code, QRVMC_SUCCESS);
			BOOST_CHECK_EQUAL(result.output_size, 0);
			BOOST_CHECK_EQUAL(gas - result.gas_left, gasUsed);
		}
	}
}

BOOST_AUTO_TEST_CASE(modexp_length_limit)
{
	// The cases of go-qrl's TestPrecompiledModExpLengthLimit: each length may be at most 1024
	// bytes (EIP-7823), and a longer one makes the call fail, which leaves it no gas. go-qrl
	// prices a length of 2**64, which would read as zero in 64 bits, at the maximum uint64, so
	// here, where a message cannot supply that much, the call runs out of gas instead.
	int64_t const gas = std::numeric_limits<int64_t>::max();
	u256 const overflow = u256(1) << 64;
	struct Case
	{
		std::string name;
		u256 baseLength;
		u256 exponentLength;
		u256 modulusLength;
		qrvmc_status_code status;
	};
	std::vector<Case> const cases{
		{"all-at-limit", 1024, 1024, 1024, QRVMC_SUCCESS},
		{"base-over-limit", 1025, 0, 0, QRVMC_FAILURE},
		{"exponent-over-limit", 0, 1025, 0, QRVMC_FAILURE},
		{"modulus-over-limit", 0, 0, 1025, QRVMC_FAILURE},
		{"base-overflows-uint64", overflow, 0, 0, QRVMC_OUT_OF_GAS},
		{"exponent-overflows-uint64", 0, overflow, 0, QRVMC_OUT_OF_GAS},
		{"modulus-overflows-uint64", 0, 0, overflow, QRVMC_OUT_OF_GAS}
	};
	for (auto const& testCase: cases)
	{
		qrvmc::Result const result = callModExpWithLengths(
			*m_qrvmcHost,
			testCase.baseLength,
			testCase.exponentLength,
			testCase.modulusLength,
			gas
		);
		BOOST_TEST_CONTEXT(testCase.name)
		{
			BOOST_CHECK_EQUAL(result.status_code, testCase.status);
			if (testCase.status == QRVMC_SUCCESS)
			{
				// A zero modulus of 1024 bytes: 1024 zero bytes, for a multiplication complexity
				// of 2 * (1024 / 8) ** 2 times 16 iterations for each exponent byte past the 32nd.
				BOOST_CHECK_EQUAL(result.output_size, 1024);
				BOOST_CHECK(std::all_of(
					result.output_data,
					result.output_data + result.output_size,
					[](uint8_t _byte) { return _byte == 0; }
				));
				BOOST_CHECK_EQUAL(gas - result.gas_left, int64_t(2 * 128 * 128) * 16 * (1024 - 32));
			}
			else
			{
				BOOST_CHECK_EQUAL(result.output_size, 0);
				BOOST_CHECK_EQUAL(result.gas_left, 0);
			}
		}
	}
}

BOOST_AUTO_TEST_CASE(code_hash_is_keccak512)
{
	// go-qrl keeps the Keccak-512 hash of the code of an account, and EXTCODEHASH pushes all of it.
	// The values are types.EmptyCodeHash and crypto.Keccak512Hash of the code 0x00, which the init
	// code below deploys, in cyyber/go-qrl at 1b8d476b2234dfe11327e2015951b306124245a6.
	h512 const emptyCodeHash(
		"0eab42de4c3ceb9235fc91acffe746b29c29a8c366b7c60e4e67c466f36a4304"
		"c00fa9caf9d87976ba469bcbe06713b435f091ef2769fb160cdab33d3670680e"
	);
	h512 const deployedCodeHash(
		"40f0a44b4452c44baf401b49411f861caac716ba87be7d6894757f1114fcec44"
		"a4d4a9f44bcab569fabc676e761fe9d097dd191d5d9c71d66250b3e867071553"
	);

	for (uint64_t precompile = 1; precompile <= 7; ++precompile)
		BOOST_TEST_CONTEXT("precompile " << precompile)
			BOOST_CHECK_EQUAL(
				QRVMHost::convertFromQRVMC(m_qrvmcHost->get_code_hash(qrvmc::address{precompile})),
				emptyCodeHash
			);
	BOOST_CHECK_EQUAL(QRVMHost::convertFromQRVMC(m_qrvmcHost->get_code_hash(qrvmc::address{8})), h512{});

	qrvmc_message message{};
	message.kind = QRVMC_CREATE;
	message.depth = 1;
	message.gas = 1000000;
	for (size_t i = 0; i < sizeof(message.sender.bytes); ++i)
		message.sender.bytes[i] = static_cast<uint8_t>(i + 1);
	bytes const initcode = fromHex("60016000f3");
	message.input_data = initcode.data();
	message.input_size = initcode.size();
	auto const result = m_qrvmcHost->call(message);
	BOOST_REQUIRE_EQUAL(result.status_code, QRVMC_SUCCESS);
	BOOST_CHECK_EQUAL(
		QRVMHost::convertFromQRVMC(m_qrvmcHost->get_code_hash(result.create_address)),
		deployedCodeHash
	);
}

BOOST_AUTO_TEST_CASE(block_hash_fills_the_word)
{
	// go-qrl hashes a block with Keccak-512, and BLOCKHASH pushes all 64 bytes of the hash.
	m_qrvmcHost->tx_context.block_number = 300;
	for (int64_t number: {44, 299})
		BOOST_TEST_CONTEXT("block " << number)
		{
			h512 const hash = QRVMHost::convertFromQRVMC(m_qrvmcHost->get_block_hash(number));
			BOOST_CHECK_EQUAL(hash, QRVMHost::blockHash(number));
			bytes const hashBytes = hash.asBytes();
			BOOST_CHECK(std::none_of(hashBytes.begin(), hashBytes.end(), [](uint8_t _byte) { return _byte == 0; }));
		}
	// Only the 256 blocks before the current one have a hash.
	for (int64_t number: {-1, 43, 300, 301})
		BOOST_TEST_CONTEXT("block " << number)
			BOOST_CHECK_EQUAL(QRVMHost::convertFromQRVMC(m_qrvmcHost->get_block_hash(number)), h512{});
}

BOOST_AUTO_TEST_SUITE_END()

}
