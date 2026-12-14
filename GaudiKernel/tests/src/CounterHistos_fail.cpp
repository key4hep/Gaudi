// SPDX-FileCopyrightText: 2022 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Accumulators/Histogram.h>
#include <Gaudi/Algorithm.h>

// we do not need a real algorithm, just enough for the compiler to reach the bit of
// code that we want to fail
extern Gaudi::Algorithm* dummy_alg;

int main() {
  Gaudi::Accumulators::Histogram<2> h2d{ dummy_alg, "h2d", "2D Histogram", { { 50, -5, 5, "X" }, { 50, -5, 5, "Y" } } };
  // Try to fill the histogram with a single parameter
  ++h2d[1.2]; // ERROR: cannot fill a 2D histogram with a single index
}
