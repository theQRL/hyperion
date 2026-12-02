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
/**
 * Optimisation stage that replaces expressions of type ``sload(x)`` by the value
 * currently stored in storage, if known.
 */

#include <libyul/optimiser/LoadResolver.h>

#include <libyul/backends/qrvm/QRVMDialect.h>
#include <libyul/backends/qrvm/QRVMMetrics.h>
#include <libyul/optimiser/Semantics.h>
#include <libyul/optimiser/CallGraphGenerator.h>
#include <libyul/optimiser/OptimizerUtilities.h>
#include <libyul/SideEffects.h>
#include <libyul/AST.h>
#include <libhyputil/VMConstants.h>
#include <libyul/Utilities.h>

#include <libqrvmasm/GasMeter.h>
#include <libhyputil/Keccak256.h>
#include <libhyputil/Keccak512.h>

#include <limits>

using namespace hyperion;
using namespace hyperion::util;
using namespace hyperion::qrvmasm;
using namespace hyperion::yul;

void LoadResolver::run(OptimiserStepContext& _context, Block& _ast)
{
	bool containsMSize = MSizeFinder::containsMSize(_context.dialect, _ast);
	LoadResolver{
		_context.dialect,
		SideEffectsPropagator::sideEffects(_context.dialect, CallGraphGenerator::callGraph(_ast)),
		containsMSize,
		_context.expectedExecutionsPerDeployment
	}(_ast);
}

void LoadResolver::visit(Expression& _e)
{
	DataFlowAnalyzer::visit(_e);

	if (FunctionCall const* funCall = std::get_if<FunctionCall>(&_e))
	{
		if (funCall->functionName.name == m_loadFunctionName[static_cast<unsigned>(StoreLoadLocation::Memory)])
			tryResolve(_e, StoreLoadLocation::Memory, funCall->arguments);
		else if (funCall->functionName.name == m_loadFunctionName[static_cast<unsigned>(StoreLoadLocation::Storage)])
			tryResolve(_e, StoreLoadLocation::Storage, funCall->arguments);
		else if (!m_containsMSize && isHashFunction(funCall->functionName.name))
		{
			YulString const function = funCall->functionName.name;
			Identifier const* start = std::get_if<Identifier>(&funCall->arguments.at(0));
			Identifier const* length = std::get_if<Identifier>(&funCall->arguments.at(1));
			if (start && length)
				if (auto const& value = keccakValue(function, start->name, length->name))
					if (inScope(*value))
					{
						_e = Identifier{debugDataOf(_e), *value};
						return;
					}
			tryEvaluateKeccak(_e, function, funCall->arguments);
		}
	}
}

void LoadResolver::tryResolve(
	Expression& _e,
	StoreLoadLocation _location,
	std::vector<Expression> const& _arguments
)
{
	if (_arguments.empty() || !std::holds_alternative<Identifier>(_arguments.at(0)))
		return;

	YulString key = std::get<Identifier>(_arguments.at(0)).name;
	if (_location == StoreLoadLocation::Storage)
	{
		if (auto value = storageValue(key))
			if (inScope(*value))
				_e = Identifier{debugDataOf(_e), *value};
	}
	else if (!m_containsMSize && _location == StoreLoadLocation::Memory)
		if (auto value = memoryValue(key))
			if (inScope(*value))
				_e = Identifier{debugDataOf(_e), *value};
}

void LoadResolver::tryEvaluateKeccak(
	Expression& _e,
	YulString _function,
	std::vector<Expression> const& _arguments
)
{
	// A Keccak-256 hash is in the low 256 bits of the word, a Keccak-512 hash fills it.
	bool const fillsWord = _function == m_dialect.wordHashFunction({});
	yulAssert(_arguments.size() == 2, "");
	Identifier const* memoryKey = std::get_if<Identifier>(&_arguments.at(0));
	Identifier const* length = std::get_if<Identifier>(&_arguments.at(1));

	if (!memoryKey || !length)
		return;

	// The costs are only correct for hashes of one VM word or less.
	GasMeter gasMeter{
		dynamic_cast<QRVMDialect const&>(m_dialect),
		!m_expectedExecutionsPerDeployment,
		m_expectedExecutionsPerDeployment ? *m_expectedExecutionsPerDeployment : 1
	};

	bigint costOfKeccak = gasMeter.costs(_e);
	bigint costOfLiteral = gasMeter.costs(
		Literal{
			{},
			LiteralKind::Number,
			// a dummy number of the width of the hash to represent it.
			YulString{(fillsWord ? std::numeric_limits<u512>::max() : u512(std::numeric_limits<u256>::max())).str()},
			{}
		}
	);

	// We skip if there are no net gas savings. The concrete costs depend on
	// the active QRVM dialect and its word-size-aware GasMeter schedule.
	if (costOfLiteral > costOfKeccak)
		return;

	std::optional<YulString> memoryContentName = memoryValue(memoryKey->name);
	if (memoryContentName && inScope(*memoryContentName))
	{
		std::optional<u512> memoryContent;
		if (AssignedValue const* value = variableValue(*memoryContentName))
			if (Literal const* literal = std::get_if<Literal>(value->value))
				memoryContent = valueOfLiteral(*literal);
		std::optional<u512> byteLength = valueOfIdentifier(length->name);
		if (memoryContent && byteLength && *byteLength <= VMWordBytes)
		{
			bytes contentAsBytes = toBigEndian(*memoryContent);
			contentAsBytes.resize(static_cast<size_t>(*byteLength));
			_e = Literal{
				debugDataOf(_e),
				LiteralKind::Number,
				YulString{(
					fillsWord ?
					u512(h512::Arith(keccak512(contentAsBytes))) :
					u512(u256(keccak256(contentAsBytes)))
				).str()},
				m_dialect.defaultType
			};
		}
	}
}
