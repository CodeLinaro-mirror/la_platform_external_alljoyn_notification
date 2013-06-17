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

import java.util.ArrayList;
import java.util.List;
import java.util.Map;

import org.alljoyn.bus.Variant;

/**
 * Receives Announcement signals and forwards them to AnnouncementListener objects
 */
public class AnnouncementReceiver implements Announcement {

	/**
	 * Announcement listener
	 */
	private List<AnnouncementListener> listeners = new ArrayList<AnnouncementListener>();
	
	/**
	 * Stores AJ BusObject identifier
	 */
	public static final String SERVICE_PATH = "/announcement";

	
	/**
	 * Add Announcement listener
	 * @param listener
	 */
	public synchronized void registerListener(AnnouncementListener listener) {
		listeners.add(listener);
	}//registerListener
	
	/**
	 * Remove Announcement Listener
	 * @param listener
	 */
	public synchronized void removeListener(AnnouncementListener listener) {
		listeners.remove(listener);
	}//removeListener
	
	/**
	 * Loop over the listeners and notify about the new Announcement
	 */
	private synchronized void notifyListeners(int version, int port, BusObjectDescription[] objectDescriptions, Map<String, Variant> serviceMetadata) {
		for (AnnouncementListener listener : listeners ) {
			listener.onReceivedAnnouncement(version, port, objectDescriptions, serviceMetadata);
		}
	}//notifyListeners
	
	/**
	 * @see com.iskoot.ioe.announce.Announcement#Announce(java.lang.String, com.iskoot.ioe.announce.BusObjectDescription[], java.util.Map)
	 */
	@Override
	public void Announce(int version, int port, BusObjectDescription[] objectDescriptions, Map<String, Variant> serviceMetadata) {
		notifyListeners(version, port, objectDescriptions, serviceMetadata);
	}//Announce

}
