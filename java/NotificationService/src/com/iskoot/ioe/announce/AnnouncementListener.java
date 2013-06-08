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

import org.alljoyn.bus.Variant;

/**
 * The interface should be implemented by the objects that are interested in receiving Announcement messages
 */
public interface AnnouncementListener {
	
	/**
	 * The method will be called when the Announce signal is received <br>
	 * Look: {@link Announcement#Announce(String, BusObjectDescription[], Map)}
	 */
	public void onReceivedAnnouncement(int version, int port, BusObjectDescription[] objectDescriptions, Map<String, Variant> serviceMetadata);

}
