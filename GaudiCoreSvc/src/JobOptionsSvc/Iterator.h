// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <boost/spirit/include/classic_position_iterator.hpp>
#include <boost/spirit/include/support_multi_pass.hpp>

using BaseIterator     = std::string::const_iterator;
using ForwardIterator  = boost::spirit::multi_pass<BaseIterator>;
using Iterator         = boost::spirit::classic::position_iterator2<ForwardIterator>;
using IteratorPosition = boost::spirit::classic::file_position_base<std::string>;
