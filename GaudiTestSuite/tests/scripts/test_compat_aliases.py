#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
"""
Created on Feb 3, 2014

@author: Marco Clemencic
"""

import re


def old_name(name):
    """
    Implement the old-style class name translation.
    """
    return re.sub(
        "[<>:,().]", "_", name.replace(" ", "").replace("&", "r").replace("*", "p")
    )


def test_aliases():
    import GaudiPluginService.cpluginsvc

    factories = GaudiPluginService.cpluginsvc.factories()
    # components to check
    components = [
        "PluginServiceTest::MyAlg",
        "PluginServiceTest::MyTemplatedAlg<int&, double*>",
    ]
    class_map = dict(zip(components, components))
    # add old style names
    class_map.update([(old_name(name), name) for name in components])

    for component in sorted(class_map):
        assert component in factories, f"missing component {component}"
        factories[component].load()
        assert (
            factories[component].classname == class_map[component]
        ), f'expected class "{class_map[component]}", found "{factories[component].classname}"'


if __name__ == "__main__":
    test_aliases()
