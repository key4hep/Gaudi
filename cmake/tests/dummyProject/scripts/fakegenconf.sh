# SPDX-FileCopyrightText: 2020 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# This script aims at faking genconf in the dummyProject
shift 6
plugin_name=$(echo $6 | sed -r -e 's/^.*lib(.*)\.so$/\1/g')
package_name=$4
mkdir -p genConfDir/${package_name}
echo "hey" > genConfDir/${package_name}/${plugin_name}.confdb
echo "hey" > genConfDir/${package_name}/${plugin_name}.confdb2_part
echo "hey" > genConfDir/${package_name}/__init__.py
echo "hey" > genConfDir/${package_name}/${plugin_name}Conf.py
