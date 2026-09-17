/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations       *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#include <Gaudi/Functional/utilities.h>

namespace Traits = Gaudi::Functional::Traits;
struct A {};
struct B {};
template <typename T>
struct First {};
template <typename T>
struct Second {};

// Case zero is a positive control: the same source and build setup must compile.
#if TRAIT_FAILURE == 1
using Tested   = Traits::use_<Traits::BaseClass_t<A>, Traits::BaseClass_t<B>>;
using Selected = Tested::BaseClass;
#elif TRAIT_FAILURE == 2
using Tested   = Traits::use_<Traits::InputHandle_t<First>, Traits::InputHandle_t<Second>>;
using Selected = Tested::InputHandle<int>;
#elif TRAIT_FAILURE == 3
using Tested   = Traits::use_<Traits::OutputHandle_t<First>, Traits::OutputHandle_t<Second>>;
using Selected = Tested::OutputHandle<int>;
#elif TRAIT_FAILURE == 4
using Tested   = Traits::use_<Traits::DerivedClass_t<A>, Traits::DerivedClass_t<B>>;
using Selected = Tested::SelfDerivedType;
#elif TRAIT_FAILURE == 5
struct Ambiguous : Traits::BaseClass_t<A>, Traits::BaseClass_t<B> {};
using Tested = Traits::use_<Ambiguous>;
#elif TRAIT_FAILURE == 6
struct Ambiguous : Traits::InputHandle_t<First>, Traits::InputHandle_t<Second> {};
using Tested = Traits::use_<Ambiguous>;
#elif TRAIT_FAILURE == 7
struct Ambiguous : Traits::OutputHandle_t<First>, Traits::OutputHandle_t<Second> {};
using Tested = Traits::use_<Ambiguous>;
#elif TRAIT_FAILURE == 8
struct Ambiguous : Traits::DerivedClass_t<A>, Traits::DerivedClass_t<B> {};
using Tested = Traits::use_<Ambiguous>;
#else
using Tested = Traits::use_<Traits::BaseClass_t<A>, Traits::BaseClass_t<A>, Traits::InputHandle_t<First>,
                            Traits::OutputHandle_t<Second>>;
#endif
static_assert( sizeof( Tested ) > 0 );
