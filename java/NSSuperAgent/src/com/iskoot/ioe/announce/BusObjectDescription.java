/******************************************************************************
 * Copyright 2013, Qualcomm Innovation Center, Inc.
 *
 *    All rights reserved.
 *    This file is licensed under the 3-clause BSD license in the NOTICE.txt
 *    file for this project. A copy of the 3-clause BSD license is found at:
 *
 *        http://opensource.org/licenses/BSD-3-Clause.
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the license is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the license for the specific language governing permissions and
 *    limitations under the license.
 ******************************************************************************/

package com.iskoot.ioe.announce;

import org.alljoyn.bus.annotation.Position;

/**
 * The utility class used to describe the announced AllJoyn.BusObject
 * The BusObject information is passed over the network via the AJ daemon.
 * The object properties populated by the AJ daemon therefore can't be encapsulated
 */
public class BusObjectDescription {
	
	/**
	 * The object path of the BusObject
	 */
	@Position(0)
	public String path;
	
	/**
	 * An array of strings where each element of the array names an AllJoyn interface 
	 * that is implemented by the given BusObject.
	 */
	@Position(1)
	public String[] interfaces;
	
	/**
	 * Constructor
	 */
	public BusObjectDescription(){}
	
}
