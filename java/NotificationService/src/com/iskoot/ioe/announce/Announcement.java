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

import java.util.Map;

import org.alljoyn.bus.BusObject;
import org.alljoyn.bus.Variant;
import org.alljoyn.bus.annotation.BusInterface;
import org.alljoyn.bus.annotation.BusSignal;

/**
 * This interface is used by AllJoyn service providers to announce about the service objects
 * and the interfaces that those objects implement
 */
@BusInterface (name = Announcement.IF_NAME)
public interface Announcement extends BusObject {

	public static final String IF_NAME = "org.alljoyn.About"; 
	/**
	 * Announce signal is used to announce a service availability and capabilities to potential service consumers 
	 * @param version
	 * @param port
	 * @param serviceName Well-known or unique bus name of the service
	 * @param objectDescriptions Descriptions of the BusObjects that make up the service 
	 * @param serviceMetadata Service specific key/value pairs
	 */
	@BusSignal(signature = "qqa(oas)a{sv}")
	public void Announce(int version, int port, BusObjectDescription[] objectDescriptions, Map<String, Variant> serviceMetadata);
}
