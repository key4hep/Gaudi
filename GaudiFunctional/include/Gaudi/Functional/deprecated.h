// SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <tuple>

namespace Gaudi::Functional::details {
  template <typename... T>
  struct type_list;

  template <typename OutputSpec, typename InputSpec, typename Traits_>
  class DataHandleMixin;

  template <typename... Out, typename... In, typename Traits_>
  class [[deprecated( "use DataHandleMixin<type_list<...>, type_list<...>, Traits> instead" )]]
  DataHandleMixin<std::tuple<Out...>, std::tuple<In...>, Traits_>
      : public DataHandleMixin<type_list<Out...>, type_list<In...>, Traits_> {
    using base_class = DataHandleMixin<type_list<Out...>, type_list<In...>, Traits_>;

  public:
    using base_class::base_class;
  };
} // namespace Gaudi::Functional::details
