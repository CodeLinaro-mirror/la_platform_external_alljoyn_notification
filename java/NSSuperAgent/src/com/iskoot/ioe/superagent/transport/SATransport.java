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

package com.iskoot.ioe.superagent.transport;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;

import org.alljoyn.bus.BusAttachment;
import org.alljoyn.bus.SignalEmitter;
import org.alljoyn.bus.SignalEmitter.GlobalBroadcast;
import org.alljoyn.bus.Status;
import org.alljoyn.bus.Variant;
import org.alljoyn.bus.alljoyn.DaemonInit;

import android.content.Context;

import com.iskoot.ioe.announce.Announcement;
import com.iskoot.ioe.announce.AnnouncementSender;
import com.iskoot.ioe.announce.BusObjectDescription;
import com.iskoot.ioe.commons.AndroidLogger;
import com.iskoot.ioe.commons.GenericLogger;


/**
 *  1. Subscribe to receive messages from producers
 *  2. Register org.alljoyn.Notification.Superagent interface 
 *  2.1 Create array of Notification.SuperAgent objects to be used to forward the received signals
 */
public class SATransport {
	
	private class SenderChannelVO {
		private SignalEmitter sEmitter;
		private ISuperAgent channel;
		private int chIdx;
		
		/**
		 * Constructor 
		 * @param obj To be used to create a channel
		 */
		public SenderChannelVO(ISuperAgent obj, int channelIndex) {
			sEmitter = new SignalEmitter(obj, SignalEmitter.GlobalBroadcast.Off);
			sEmitter.setSessionlessFlag(true);
			sEmitter.setTimeToLive(SENDING_SIGNAL_TTL);
			channel  = sEmitter.getInterface(ISuperAgent.class);
			
			chIdx    = channelIndex;
		}

		/**
		 * @return Returns SuperAgent sender channel
		 */
		public ISuperAgent getChannel() {
			return channel;
		}
		
		/**
		 * Returns channel index
		 * @return
		 */
		public int getChIdx() {
			return chIdx;
		}
		
	}//class
	
	//==================================================//
	
	private static final String TAG = "sag" + SATransport.class.getSimpleName(); 

	static {
		System.loadLibrary("alljoyn_java");
	}
	
	/**
	 * Transport is driven as singletons
	 */
	private static SATransport self = new SATransport();

	/**
	 * Number of sending channels
	 */
	private static final int NUM_SENDING_CHANNELS	 = 4;
	
	/**
	 * TTL of the sent signal in seconds
	 */
	private static final int SENDING_SIGNAL_TTL      = 120;
	
	/**
	 * Logger
	 */
	private GenericLogger logger;
	
	/**
	 * Reference to BusAttachment
	 */
	private BusAttachment busAttachment;

	/**
	 * List of channels to send super agent signals
	 */
	private List<SenderChannelVO> senderChannels;
	
	/**
	 * Sender channels running index
	 */
	private int channelsIndex = 0;
	
	/**
	 * Returns instance of SATransport
	 * @return
	 */
	public static SATransport getInstance() {
		return self;
	}//getInstance
	
	/**
	 * Constructor
	 */
	private SATransport() {
		logger = new AndroidLogger();
		logger.info(TAG, "SATransport is started");
	}
	
	/**
	 * Get logger
	 * @return
	 */
	public GenericLogger getLogger() {
		return logger;
	}
	
	/**
	 * Returns reference to the BusAttachment that is in use
	 * @return
	 */
	public BusAttachment getBusAttachment() {
		return busAttachment;
	}
	
	/**
	 * Starts SuperAgent activity
	 * @param context The Context object
	 * @throws SuperAgentException On SuperAgent functionality fail
	 */
	public void start(Context context) throws SuperAgentException {
		startAJ(context);
		startAnnouncement();
		prepareSendingChannels();
		registerOnSignalReceiving();
	}//start

	/**
	 * Returns the sending channel, used to send SuperAgent signal
	 * @return
	 */
	public synchronized ISuperAgent getSendingChannel() {
		ISuperAgent channel = null;
		int senderChannelsSize  = senderChannels.size();
		if ( senderChannelsSize == 0 ) {
			logger.error(TAG, "No sending channels found !!!");
			return null;
		}
		
		SenderChannelVO chVO = senderChannels.get(channelsIndex);
		channel              = chVO.getChannel();
		channelsIndex        = ++channelsIndex % senderChannelsSize;
		
		logger.debug(TAG, "Returning sender channel, number: " + chVO.getChIdx());
		return channel;
	}//getSendingChannel
	
	//================================================//
	
	/**
	 * Creates busAttachments and connects to bus
	 * @param Context
	 * @return boolean TRUE if AJ started successfully
	 */
	private void startAJ(Context context) throws SuperAgentException {
		logger.info(TAG, "Starting AllJoyn");
		DaemonInit.PrepareDaemon(context);
		busAttachment = new BusAttachment("SuperAgent", BusAttachment.RemoteMessage.Receive);
		
		Status conStatus = busAttachment.connect(); 
		if ( conStatus != Status.OK ) {
			logger.error(TAG, "Failed connect to bus, Error: " + conStatus);
			throw new SuperAgentException("Failed connect to bus, Error: " + conStatus);
		}
		
		logger.info(TAG, "SuperAgent created, dbus unique name: '" + busAttachment.getUniqueName() + "'");
	}//createAttachmentAndConnect
	
	/**
	 * Create sending channels
	 * @return
	 */
	private void prepareSendingChannels() {
		senderChannels = new ArrayList<SenderChannelVO>();
		logger.info(TAG, "Preparing sending channels");

		for (int i=1; i <= NUM_SENDING_CHANNELS; ++i) {
			ISuperAgent regObj = new SuperAgentChannel();
			Status status      = busAttachment.registerBusObject(regObj, "/sachannel_" + i);
			if ( status != Status.OK ) {
				logger.warn(TAG, "Failed to register sending channel: " + i);
				continue;
			}
			
			logger.debug(TAG, "Channel: # " + i + " is ready");
			senderChannels.add( new SenderChannelVO(regObj, i) );
		}//for
	}//prepareSendingChannels
	
	/**
	 * Subscribe to receive signals from producers
	 * throws SuperAgentException When failed to subscribe on receiving producer's signals
	 */
	private void registerOnSignalReceiving() throws SuperAgentException {
		logger.info(TAG, "Register to receive Producer's signals");
		NotificationTransport consObj= new NotificationTransportConsumer();
		Status status = busAttachment.registerBusObject(consObj, NotificationTransportConsumer.SERVICE_PATH);
		if (status != Status.OK) {
			logger.error(TAG, "Failed to register producer object receiver");
			throw new SuperAgentException("Failed to register producer object receiver");
		}

		status = busAttachment.registerSignalHandlers(consObj);
		if ( status != Status.OK ) {
			logger.error(TAG, "Failed to register Producer's signal handler");
			throw new SuperAgentException("Failed to register Producer's signal handler");
		}
		
		busAttachment.addMatch("sessionless='t',interface='org.alljoyn.Notification'");
		logger.info(TAG, "Ready to receive signals");
	}//subscribeOnSignalReceiving
	
	/**
	 * start announcing the SA for consumers to find it
	 */
	private void startAnnouncement(){
		logger.info(TAG, "Preparing to announce SA");
		AnnouncementSender announcementSender = new AnnouncementSender();
		busAttachment.registerBusObject(announcementSender, AnnouncementSender.SERVICE_NAME);
		SignalEmitter announcementSignalEmitter = new SignalEmitter(announcementSender, GlobalBroadcast.Off);
		announcementSignalEmitter.setSessionlessFlag(true);
		announcementSignalEmitter.setTimeToLive(0);
		Announcement sender = announcementSignalEmitter.getInterface(Announcement.class);
		
		BusObjectDescription busObjectDesc = new BusObjectDescription();
		busObjectDesc.path = "/superAgent";
		busObjectDesc.interfaces = new String[]{"org.alljoyn.Notification.Superagent"};
		logger.info(TAG, "Starting to announce SA");
		sender.Announce(1, 1000, new BusObjectDescription[]{busObjectDesc}, new HashMap<String,Variant>());
		logger.info(TAG,"announcement serial number: '" + announcementSignalEmitter.getMessageContext().serial + "'");
	}
}
