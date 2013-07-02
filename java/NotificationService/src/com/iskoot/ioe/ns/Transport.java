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


package com.iskoot.ioe.ns;

import java.lang.reflect.Method;
import java.util.EnumMap;
import java.util.Map;
import java.util.concurrent.RejectedExecutionException;
import java.util.concurrent.atomic.AtomicBoolean;

import org.alljoyn.bus.BusAttachment;
import org.alljoyn.bus.BusObject;
import org.alljoyn.bus.PasswordManager;
import org.alljoyn.bus.SessionOpts;
import org.alljoyn.bus.Status;
import org.alljoyn.bus.Variant;

import com.iskoot.ioe.announce.Announcement;
import com.iskoot.ioe.announce.AnnouncementListener;
import com.iskoot.ioe.announce.AnnouncementReceiver;
import com.iskoot.ioe.announce.BusObjectDescription;
import com.iskoot.ioe.ns.commons.GenericLogger;
import com.iskoot.ioe.ns.commons.NativePlatform;
import com.iskoot.ioe.ns.commons.NativePlatformFactory;
import com.iskoot.ioe.ns.commons.NativePlatformFactoryException;

class Transport implements AnnouncementListener{
	
	private static final String TAG = "ioe" + Transport.class.getSimpleName(); 
	
	/**
	 * Reference to Transport object
	 */
	private static Transport transport = new Transport();
	
		
	/**
	 * The interface name of the Notification Service
	 * Used to receive session less signals directly from producer (without Super Agent) 
	 */
	private static final String NOTIF_PRODUCER_IFNAME 	    = "org.alljoyn.Notification";
	
		
	/**
	 * The name of the announcement signal
	 */
	private static final String ANNOUNCE_SIGNAL_NAME        = "Announce";
	
	/**
	 * The name of the notification signal
	 */
	private static final String NOTIF_SIGNAL_NAME           = "notify";

	
	/**
	 * The basic addMatch rule to receive session less signals(SLS) 
	 */
	private static final String NOTIF_SLS_BASIC_RULE        = "sessionless='t'";
	
	/**
	 * The daemon should advertise itself "quietly" (directly to the calling port)
	 * This is to reply directly to a TC looking for a daemon 
	 */
	private static final String DAEMON_NAME                 = "org.alljoyn.BusNode.IoeService";
	
	/**
	 * The daemon should advertise itself "quietly" (directly to the calling port)
	 * This is to reply directly to a TC looking for a daemon 
	 */
	private static final String DAEMON_QUIET_PREFIX         = "quiet@";
	
	/**
	 * Reference to native platform object
	 */
	private NativePlatform nativePlatform;
	
	/**
	 * Reference to BusAttachment object
	 */
	private BusAttachment busAttachment;
	
	/**
	 * TRUE if the BusAttachment was created by the Transport, as an opposite to providing the Transport with 
	 * the BusAttachment by the setBusAttachment() method 
	 */
	private boolean isSelfCreatedBusAttachment;
	
	/**
	 * Reference to NotificationReceiver object
	 */
	private NotificationReceiver notificationReceiver;
	
	/**
	 * TRUE if we need to look for the SuperAgent
	 */
	private boolean isNeedSearchSA    = true;
	
	/**
	 * TRUE means received message from SuperAgent, possible to stop receiving message from a regular consumers
	 */
	private AtomicBoolean isSuperAgentFound;
	
	/**
	 * TRUE means to stop sending notification messages
	 */
	private boolean stopSending       = false;
	
	/**
	 * TRUE means stop forwarding notification messages to notificationReceiver
	 */
	private boolean stopReceiving     = false;
	
	/**
	 * Received TRUE if sender transport was already called
	 */
	private boolean isSenderTransportCalled   = false;
	
	/**
	 * Receives TRUE if receiver transport was called
	 */
	private boolean isReceiverTransportCalled = false;
	
	/**
	 * Map NotificationMessageType to transport object
	 */
	private Map<NotificationMessageType,TransportChannelObject> transportProducerChannels;
	
	/**
	 * Notification transport producer
	 * Receives and handles session less signals from a regular producers
	 */
	private NotificationTransport fromProducerChannel; 
	
	/**
	 * Notification transport super agent
	 * Receives and handles session less signals from Super Agent
	 */
	private NotificationTransport fromSuperAgentChannel; 
	
	/**
	 * Notification transport super agent announcement
	 * Receives and handles session less signals from Super Agent
	 */
	private AnnouncementReceiver fromSuperAgentAnnounce;
	
	/**
	 * The addMatch rule we used to receive signals
	 */
	private StringBuilder signalReceiverMatchRule;
	
	/**
	 * Pool of threads that is used to return the received notifications to a {@link NotificationReceiver} 
	 */
	private TransportReceiverPoolManager receiverPool;
	
	/**
	 * Return the Transport object
	 * @return
	 */
	public static Transport getInstance() {
		return transport;
	}//getInstance

	/**
	 * Constructor
	 * private constructor - to avoid creation of Transport object by other classes
	 */
	private Transport() {}//Constructor
		
	/**
	 * Set busAttachment object
	 * @param busAttachment
	 */
	public void setBusAttachment(BusAttachment busAttachment) throws NotificationServiceException {
		GenericLogger logger = getLogger();
		if ( this.busAttachment != null ) {
			logger.error(TAG, "BusAttachment already exists, throws exception");
			throw new NotificationServiceException("Bus attachment already exists, should be set once before call to initSend or initReceive");
		}
		if ( !busAttachment.isConnected() ) {
			logger.error(TAG, "The received BusAttachment is not connected to the AllJoyn bus");
			throw new NotificationServiceException("The Received BusAttachment is not connected to the AllJoyn bus");
		}
		
		logger.debug(TAG, "Received BusAttachment setting it to be used later");
		this.busAttachment          = busAttachment;
		isSelfCreatedBusAttachment  = false;
	}//setBusAttachment
	
	/**
	 * Returns reference to the BusAttachment
	 * @return
	 */
	public BusAttachment getBusAttachment() {
		return busAttachment;
	}
	
	/**
	 * @return Returns TRUE if SuperAgent was found
	 */
	public synchronized boolean getIsSuperAgentFound() {
		return isSuperAgentFound.get();
	}//getSuperAgentFound
	
	/**
	 * Set notificationReceiver object
	 * This will be used to call back the receiver once, we received a notification 
	 * @param notificationReceiver
	 */
	public void setNotificationReceiver(NotificationReceiver notificationReceiver){
		this.notificationReceiver = notificationReceiver;
	}//setNotificationReceiver
	
	/**
	 * @param platformArgs Map: Key is a fully qualified class name as returned by Class.getName(); 
	 * <br>Value is an Object expected for the platform OS.
	 * <br><br>
	 * <b>For example:</b> <br>
	 * For Android provide as key "android.content.Context" and "Context" object as a value
	 * <br>
	 * @return
	 */
	public boolean startSenderTransport(Map<String, Object> platformArgs) {
		GenericLogger logger;
		try {
			logger = getLogger();
		}
		catch (NotificationServiceException nse) {
			return false;
		}
		
		if ( isSenderTransportCalled ) {
			logger.debug(TAG, "Sender transport was started before, returning");
			return true;
		}
		
		logger.debug(TAG, "Starting sender transport");

		if ( !startAJ(logger, platformArgs) ) {
			return false;
		}
				
		
		//Creating transportChannel objects
		transportProducerChannels = new EnumMap<NotificationMessageType, TransportChannelObject>(NotificationMessageType.class);
		try {
			for ( NotificationMessageType messageType : NotificationMessageType.values() ) {
				transportProducerChannels.put(messageType,  new TransportChannelObject(messageType, busAttachment, nativePlatform));
			}
		}
		catch (NotificationServiceException nse) {
			logger.error(TAG, nse.getMessage());
			stopSenderTransport(logger);            // We failed to create a channel, stopSenderTransport to allow recovery
			return false;
		}
		
		
		isSenderTransportCalled = true;
		return true;
	}//startSenderTransport
	
	/**
	 * @param platformArgs Map: Key is a fully qualified class name as returned by Class.getName(); 
	 * <br>Value is an Object expected for the platform OS.
	 * <br><br>
	 * <b>For example:</b> <br>
	 * For Android provide as key "android.content.Context" and "Context" object as a value
	 * <br>
	 * @return
	 */
	public boolean startReceiverTransport(Map<String, Object> platformArgs) {
		GenericLogger logger;
		try {
			logger = getLogger();
		}
		catch (NotificationServiceException nse) {
			return false;
		}
		
		if ( isReceiverTransportCalled ) {
			logger.debug(TAG, "Receiver transport was started before, returning");
			return true;
		}
		
		logger.debug(TAG, "Starting receiver transport");

		if ( !startAJ(logger, platformArgs) ) {
			return false;
		}
		
		//Save the basic rule of receiving session less signals
		signalReceiverMatchRule = new StringBuilder(NOTIF_SLS_BASIC_RULE);
		
		isSuperAgentFound       = new AtomicBoolean(false);
		
		if ( isNeedSearchSA ) {
			logger.debug(TAG, "Need to search for SuperAgent, register SuperAgent signal receiver , announcement receiver and then Producer signal receiver");
			
			fromSuperAgentChannel = new NotificationTransportConsumer(NotificationTransportConsumer.FROM_SUPERAGENT_RECEIVER_PATH); 
			if ( !registerSignalHandlerChannel(logger, fromSuperAgentChannel, NotificationTransportConsumer.FROM_SUPERAGENT_RECEIVER_PATH, NotificationTransportSuperAgent.IF_NAME) ) {
				logger.error(TAG, "Failed to register SuperAgent signal handler");
				return false;
			}
			
			fromSuperAgentAnnounce = new AnnouncementReceiver();
			fromSuperAgentAnnounce.registerListener(this);
			if ( !registerObjectAndSetSignalHandler(logger, Announcement.IF_NAME, ANNOUNCE_SIGNAL_NAME, getAnnouncmentSignalMethod(logger), fromSuperAgentAnnounce, AnnouncementReceiver.SERVICE_PATH)) {
				logger.error(TAG, "Failed to register SuperAgent announce signal handler");
				stopReceiverTransport(logger);
				return false;
			}			

		}//if :: isNeedSearchSA
		
		logger.debug(TAG, "Registering to receive signals from producers");
		fromProducerChannel = new NotificationTransportConsumer(NotificationTransportConsumer.FROM_PRODUCER_RECEIVER_PATH);
		
		if ( !registerSignalHandlerChannel(logger, fromProducerChannel, NotificationTransportConsumer.FROM_PRODUCER_RECEIVER_PATH, NOTIF_PRODUCER_IFNAME) ) {
			logger.error(TAG, "Failed to register Producer signal handler");
			return false;
		}
		
		//signalReceiverMatchRule.append(",interface='" + NOTIF_PRODUCER_IFNAME + "'");
		String matchRuleStr = signalReceiverMatchRule.toString();
		Status status       = busAttachment.addMatch(matchRuleStr);
		if ( status == Status.OK ) {
			logger.debug(TAG, "The signal handler match rule: '" + matchRuleStr + "' added successfully, signal handler established");
		}
		else {			
			logger.error(TAG, "Failed to add match rule: '" + matchRuleStr + "', signal handler not established");
			stopReceiverTransport(logger);
			return false;
		}
		
		//Initialize the receiver pool of threads 
		receiverPool = new TransportReceiverPoolManager();
		
		isReceiverTransportCalled = true;
		return true;
	}//startReceiverTransport

	/**
	 * Called when we need to send a signal
	 * @param protoVersion SDK version
	 * @param msgId notification Id the id of the sent signal
	 * @param messageType  The message type of the sent message
	 * @param deviceId Device id
	 * @param deviceName Device name
	 * @param appId App id
	 * @param appName App name
	 * @param attributes All the notification metadata
	 * @param customAttributes The customAttributes
	 * @param text Array of texts to be sent
	 * @param ttl Notification message TTL 
	 * @throws NotificationServiceException
	 */
	public void sendNotification(int protoVersion, int msgId, NotificationMessageType messageType, String deviceId, String deviceName, byte[] appId, String appName, Map<Integer, Variant> attributes, Map<String, String> customAttributes,TransportNotificationText[] text, int ttl) throws NotificationServiceException {
		GenericLogger logger;
		try {
			logger = getLogger();
		}
		catch (NotificationServiceException nse) {
		    throw nse;
		}
		if (!isSenderTransportCalled){
			logger.error(TAG,"Notification service is not running, can't send message");
			throw new NotificationServiceException("Notification service is not running, can't send message");
		}
		if (stopSending){
			logger.debug(TAG, "In stopSending mode NOT sending notification!!!");
			return;
		}
		//send this notification to the correct object based on messageType
		transportProducerChannels.get(messageType).sendNotification(protoVersion,
																	msgId,																	
																	messageType.getTypeId(),
																	deviceId,
																	deviceName,
																	appId,
																	appName,												
																	attributes,
																	customAttributes,
																	text,
																	ttl
	    );
	}//sendNotification

	/**
	 * Cancel the last message sent for the given messageType
	 * @param messageType
	 * @throws NotificationServiceException 
	 */
	public void deleteLastMessage(NotificationMessageType messageType) throws NotificationServiceException {
		GenericLogger logger;
		try {
			logger = getLogger();
		}
		catch (NotificationServiceException nse) {
		    throw nse;
		}

		if ( !isSenderTransportCalled ) {
			logger.error(TAG,"Notification service is not running, can't delete message");
			throw new NotificationServiceException("Notification service is not running, can't delete message");
		}
		
  		//delete the last message that is in this messageType
		transportProducerChannels.get(messageType).deleteNotification();
	}//deleteLastMessage

	
	/**
	 * Received notification, call the notification receiver callback to return it
	 * @param notificaion
	 */
	public void onReceivedNotification(final Notification notification) {
		GenericLogger logger;
		try {
			logger = getLogger();
		}
		catch (NotificationServiceException nse) {
		    System.err.println("Could not get logger in receive notification error: " + nse.getMessage());
		    return;
		}    
		if (stopReceiving) {
			logger.debug(TAG, "In stopSending mode NOT delivering notifications!!!");
			return;
		}

		try {
			receiverPool.execute(
					new Runnable() {
						@Override
						public void run() {
							notificationReceiver.receive(notification);
						}
					}//runnable
			);
		}
		catch(RejectedExecutionException ree) {
			logger.error(TAG, "Failed to return a received notification, id: '" + notification.getMessageId() + "', Error: '" + ree.getMessage());
		}
	}//onReceivedNotification
	
	/**
	 * Called on receiving an Announcement signal
	 */
	@Override
	public void onReceivedAnnouncement(int version, int port, BusObjectDescription[] objectDescriptions, Map<String, Variant> serviceMetadata) {
		GenericLogger logger;
		try {
			logger = getLogger();
		}
		catch (NotificationServiceException nse) {
		    System.err.println("Could not get logger in onReceivedAnnouncement error: " + nse.getMessage());
		    return;
		}
		
		BusAttachment busAttachment = transport.getBusAttachment();
		busAttachment.enableConcurrentCallbacks();
		
		//if SA is already found no need in parsing this announcement		
		if (isSuperAgentFound.get()) {
		    return;	
		}
		for (BusObjectDescription bod: objectDescriptions){
			logger.debug(TAG, "Received announcement signal");
			for (String ifName: bod.interfaces){
				if (NotificationTransportSuperAgent.IF_NAME.equals(ifName)){
					logger.debug(TAG, "Received announcement signal from SA, setting isSuperAgentFound to true");
					isSuperAgentFound.set(true);
					onReceivedFirstSuperAgentNotification(busAttachment.getMessageContext().sender);
					return;
				}
			}
		}
	}
	
	/**
	 * When received first Notification from SuperAgent:
	 * 1. Unregister producer signal handler
	 * 2. remove existing match rule
	 * 3. add match rule only of SuperAgent 
	 */
	public void onReceivedFirstSuperAgentNotification(String superAgentUniqueName) {
		GenericLogger logger;
		try {
			logger = getLogger();
		}
		catch (NotificationServiceException nse) {
		    System.err.println("Could not get logger in onReceivedFirstSuperAgentNotification error: " + nse.getMessage());
		    return;
		}
		
		logger.debug(TAG, "Set SuperAgent found as TRUE");
		isSuperAgentFound.set(true);
		
		logger.debug(TAG, "Unregister fromProducer signal handler");
		busAttachment.unregisterSignalHandler(fromProducerChannel, getNotificationConsumerSignalMethod(logger));
		
		logger.debug(TAG, "Unregister fromProducer bus object");
		busAttachment.unregisterBusObject(fromProducerChannel);
		
		logger.debug(TAG, "Unregister Announcment signal handler");
		busAttachment.unregisterSignalHandler(fromSuperAgentAnnounce, getAnnouncmentSignalMethod(logger));
		
		logger.debug(TAG, "Unregister announcment bus object");
		busAttachment.unregisterBusObject(fromSuperAgentAnnounce);
		fromSuperAgentAnnounce.removeListener(this);
		
		String previousRule = signalReceiverMatchRule.toString();
		signalReceiverMatchRule.setLength(0);
		
		//TODO redesign
		//Build the new signal receiving match rule
		signalReceiverMatchRule.append(NOTIF_SLS_BASIC_RULE)
							 //  .append(",interface='")
							 //  .append(NOTIF_SUPER_AGENT_IFNAME)
							 //  .append("',sender='")              
							   .append(",sender='")
							   .append(superAgentUniqueName)
							   .append("'");
		
		String newRule = signalReceiverMatchRule.toString();
		logger.debug(TAG, "Adding the new addMatch rule: '" + newRule + "'");
		busAttachment.addMatch(newRule);
		logger.debug(TAG, "Remove the previous addMatch rule: " + previousRule);
		busAttachment.removeMatch(previousRule);
	}//onReceivedFirstSuperAgentNotification
	
	/**
	 * Stop Notification Service
	 * @throws NotificationServiceException
	 */
	public void shutdown() throws NotificationServiceException {
		GenericLogger logger = getLogger();
		
		if ( busAttachment == null ) {
			logger.error(TAG,"No BusAttachment defined,  can't execute shutdown");
			throw new NotificationServiceException("No BusAttachment defined, can't execute shutdown");
		}
		
		logger.debug(TAG, "Shutdown called, stopping sender and receiver transports");
		stopSenderTransport(logger);
		stopReceiverTransport(logger);
		
		if ( isSelfCreatedBusAttachment ) {
			logger.debug(TAG, "Disconnecting BusAttachment");
			busAttachment.disconnect();
			
			logger.debug(TAG, "Releasing all the resources");
			busAttachment.release();
			logger.debug(TAG, "After release call");
			isSelfCreatedBusAttachment = false;
		}
			
		busAttachment = null;
	}//shutdown
	
	/**
	 * Verifies that sender transport was started, then calls stopSenderTransport() 
	 * @throws NotificationServiceException
	 */
	public void stopSender() throws NotificationServiceException {
		GenericLogger logger = getLogger();
		
		if ( !isSenderTransportCalled ) {
			logger.error(TAG, "Sender service wasn't started");
			throw new NotificationServiceException("Sender service wasn't started");
		}
		
		logger.debug(TAG, "Stopping sender transport");
		stopSenderTransport(logger);
	}//stopSender
	
	/**
	 * Verifies that receiver transport was started, then calls stopReceiverTransport()
	 * @throws NotificationServiceException
	 */
	public void stopReceiver() throws NotificationServiceException {
		GenericLogger logger = getLogger();
		
		if ( !isReceiverTransportCalled ) {
			logger.error(TAG, "Receiver service wasn't started");
			throw new NotificationServiceException("Receiver service wasn't started");
		}
		logger.debug(TAG, "Stopping receiver transport");
		stopReceiverTransport(logger);
	}//stopReceiver
	
	/**
	 * Uses setNativePlatform to receive the GenericLogger
	 * @return GenericLogger Returns GenericLogger
	 * @throws NotificationServiceException thrown if no native platform object is defined
	 */
	public GenericLogger getLogger() throws NotificationServiceException {
		setNativePlatform();
		return nativePlatform.getNativeLogger();
	}//getLogger
	
	/**
	 * Returns sessionOpts object
	 * @return
	 */
	public SessionOpts getSessionOpts() {
		SessionOpts sessionOpts   = new SessionOpts();
	    sessionOpts.traffic       = SessionOpts.TRAFFIC_MESSAGES;   // Use reliable message-based communication to move data between session endpoints
	    sessionOpts.isMultipoint  = false;                          // A session is multi-point if it can be joined multiple times 
	    sessionOpts.proximity     = SessionOpts.PROXIMITY_ANY;      // Holds the proximity for this SessionOpt
	    sessionOpts.transports    = SessionOpts.TRANSPORT_ANY;      // Holds the allowed transports for this SessionOpt
	    return sessionOpts;
	}
	
	//********************* PRIVATE METHODS *********************//

	/**
	 * Register channel object to receive Notification signals 
	 * @param logger
	 * @param receiverChannel Receiver channel object
	 * @param receiverChannelServicePath The service path of the receiver channel object
	 * @param signalHandlerIfName The interface name the receiver channel is listening
	 * @param signalName The signal name that belongs to the interface name
	 * @return TRUE on success or FALSE on fail
	 */
	private boolean registerSignalHandlerChannel (GenericLogger logger, NotificationTransport receiverChannel, String receiverChannelServicePath, String signalHandlerIfName) {
		logger.debug(TAG, "Registering signal handler for interface: '" + signalHandlerIfName + "' servicePath: " + receiverChannelServicePath);

		boolean regRes = registerObjectAndSetSignalHandler(logger, signalHandlerIfName, NOTIF_SIGNAL_NAME, getNotificationConsumerSignalMethod(logger), receiverChannel, receiverChannelServicePath);

		if ( !regRes ) {
			stopReceiverTransport(logger);       // Stop receiver transport to allow later recovery
			return false;
		}
			
		return true;
	}//registerSignalHandlerChannel
	
	/**
	 * Uses NativePlatformFactory to receive NativePlatform object
	 * @throws NotificationServiceException thrown if failed to receive native platform factory
	 */
	private void setNativePlatform() throws NotificationServiceException {
		if ( nativePlatform == null ) {
			try {
				nativePlatform = NativePlatformFactory.getPlatformObject();
			}
			catch (NativePlatformFactoryException npfe) {
				throw new NotificationServiceException(npfe.getMessage());
			}
		}
	}//setNativePlatform
		
	/**
	 * Calls native platform to perform initial settings
	 * @param isLoadLib Whether native needs to load an AJ library
	 * @param platformArgs Native platform configuration args
	 * @return Returns TRUE if configuration succeeded, otherwise FALSE
	 */
	private boolean performInitialSettings(boolean isLoadLib, Map<String, Object> platformArgs) {
		try {
			nativePlatform.performInitialSettings(platformArgs, isLoadLib);
			return true;
		}
		catch (NativePlatformFactoryException npfe) {
			return false;
		}
	}//configureNativePlatform
	
	/**
	 * Creates busAttachments and connects to bus
	 * @param logger
	 * @param platformArgs
	 * @return boolean TRUE if AJ started successfully
	 */
	private boolean startAJ(GenericLogger logger, Map<String, Object> platformArgs) {		
		if ( busAttachment != null ) {
			logger.debug(TAG, "BusAttachment already exists");
			logger.debug(TAG, "Using bus attachment: '" + busAttachment.getUniqueName() + " '");
			// Possibly we still need to perform initial settings for certain platform
			// that doesn't perform just AJ library loading
			return performInitialSettings(false, platformArgs) ? true : false;
		}
		
		//BusAttachment == null
		boolean retVal = true;
		//native platform initial settings - load AJ lib
		if ( !performInitialSettings(true, platformArgs) ) {
			logger.error(TAG, "Failed to perform initial settings");
			retVal = false;
		}
		else {
			logger.debug(TAG, "No BusAttachment found, creating and trying to connect");
			busAttachment = new BusAttachment("NotificationService", BusAttachment.RemoteMessage.Receive);
			
			//TODO redesigning - remove log rows
			//busAttachment.setDaemonDebug("ALL", 7);
			//busAttachment.setLogLevels("ALLJOYN=7");
			//busAttachment.setLogLevels("ALL=7");
			//busAttachment.useOSLogging(true);
			
			//setting the password for the daemon to allow thin clients to connect
			logger.debug(TAG, "Setting daemon password");
			Status pasStatus = PasswordManager.setCredentials("ALLJOYN_PIN_KEYX", "000000");
			
			
			if ( pasStatus != Status.OK ) {
				logger.error(TAG, "Failed to set password for daemon, Error: " + pasStatus);
			}
			
			Status conStatus = busAttachment.connect(); 
			if ( conStatus != Status.OK ) {
				logger.error(TAG, "Failed connect to bus, Error: " + conStatus);
				retVal = false;
			}
			
			//Advertise the daemon so that the thin client can find it
			advertiseDaemon(logger);
			
			isSelfCreatedBusAttachment = true;
		}
		
		logger.debug(TAG, "Using bus attachment: '" + busAttachment.getUniqueName() + " '");
		return retVal;
	}//createAttachmentAndConnect
	
	/**
	 * Advertise the daemon so that the thin client can find it
	 * @param logger
	 */
	private void advertiseDaemon(GenericLogger logger) {
		//request the name	
		int flag = BusAttachment.ALLJOYN_REQUESTNAME_FLAG_DO_NOT_QUEUE;
		Status reqStatus = busAttachment.requestName(DAEMON_NAME, flag);
		if (reqStatus == Status.OK) {
			//advertise the name with a quite prefix for TC to find it
			Status adStatus = busAttachment.advertiseName(DAEMON_QUIET_PREFIX + DAEMON_NAME, SessionOpts.TRANSPORT_ANY);
			if (adStatus != Status.OK){
				busAttachment.releaseName(DAEMON_NAME);
				logger.debug(TAG, "failed to advertise daemon name " + DAEMON_NAME);
			}
			else{
				logger.debug(TAG, "Succefully advertised daemon name " + DAEMON_NAME);
			}
		}	
	}

	/**
	 * Register bus object that is intended to be signal handler
	 * @param logger
	 * @param ifName Interface name that signal handler object belongs to
	 * @param signalName 
	 * @param handlerMethod The reflection of the method that is handling the signal 
	 * @param toBeRegistered The object to be registered on the bus and set to be signal handler
	 * @param servicePath The identifier of the object
	 * @return TRUE on success and FALSE on fail
	 */
	private boolean registerObjectAndSetSignalHandler(GenericLogger logger, String ifName, String signalName, Method handlerMethod, BusObject toBeRegistered, String servicePath) {
		logger.debug(TAG, "Registering BusObject and setting signal handler, IFName: '" + ifName + ", method: '" + handlerMethod.getName() + "'");
		Status status = busAttachment.registerBusObject(toBeRegistered, servicePath);
		if ( status != Status.OK ) {
			logger.error(TAG, "Failed to register bus object, status: " + status);
			return false;
		}
				
		status = busAttachment.registerSignalHandler(ifName, signalName, toBeRegistered, handlerMethod);
		if ( status != Status.OK ) {
			logger.error(TAG, "Failed to register signal handler, status: " + status);
			return false;
		}
		return true;
	}//registerObjectAndSetSignalHandler

	/**
	 * Returns reflection of {@link NotificationTransport#notify} method
	 * Used to register signal handler dynamically (without signal annotation on the method) 
	 * @return Method object or NULL if failed to retrieve
	 */
	private Method getNotificationConsumerSignalMethod(GenericLogger logger) {
		Method  retMethod;
		try {
			retMethod = NotificationTransport.class.getMethod(NOTIF_SIGNAL_NAME,
														      Integer.TYPE,   				      // protoVersion
														      Integer.TYPE,   			          // msgId,														      
														      Short.TYPE,	 				      // messageType,
														      String.class,                       // deviceId,
														      String.class,                       // deviceName,
														      byte[].class,   				      // appId,
														      String.class,   				      // appName,														
														      Map.class,		 				  // attributes
														      Map.class,      				  	  // customAttributes
														      TransportNotificationText[].class   // text
			);
		}
		catch(Exception ex) {
			logger.error(TAG, "Failed to get a reflection for the signal method: '" + NOTIF_SIGNAL_NAME + "', Error: " + ex.getMessage());
			return null;
		}
		
		return retMethod;
	}//getNotificationTransportSignalMethod
	
	/**
	 * Returns reflection of {@link NotificationTransport#notify} method
	 * Used to register signal handler dynamically (without signal annotation on the method) 
	 * @return Method object or NULL if failed to retrieve
	 */
	private Method getAnnouncmentSignalMethod(GenericLogger logger) {
		Method  retMethod;
		try {
			retMethod = Announcement.class.getMethod(ANNOUNCE_SIGNAL_NAME,
														Integer.TYPE,				  // version
														Integer.TYPE,                 // port
													    BusObjectDescription[].class, // objectDescriptions																								
														Map.class		 			  // serviceMetadata
			);
		}
		catch(Exception ex) {
			logger.error(TAG, "Failed to get a reflection for the signal method: '" + ANNOUNCE_SIGNAL_NAME + "', Error: " + ex.getMessage());
			return null;
		}
		
		return retMethod;
	}//getAnnouncmentSignalMethod
	
	/**
	 * Looping through transportProducerChannels and calls clean on the TransportObjectUtil
	 * then set transportProducerChannels to NULL and isSenderTransportCalled to false
	 */
	private void stopSenderTransport(GenericLogger logger) {
		logger.debug(TAG, "Stopping SenderTransport");
		if ( transportProducerChannels != null ) {
			for (NotificationMessageType pr : transportProducerChannels.keySet()) {			
				transportProducerChannels.get(pr).clean(busAttachment);
			}
		}
		
		transportProducerChannels = null;
		isSenderTransportCalled   = false;
	}//cleanTransportProducerChannel
	
	/**
	 * Unregister transportConsumerChannel BusObject and SignalHandler
	 * Test isNeedSearchSA if TRUE refer.
	 * Set isReceiverTransportCalled to FALSE
	 * @param logger
	 */
	private void stopReceiverTransport(GenericLogger logger) {
		logger.debug(TAG, "Stopping ReceiverTransport");

		if ( fromSuperAgentChannel != null ) {
			logger.debug(TAG, "We had to search for SuperAgent, cleaning up...");
			logger.debug(TAG, "Unregister from SuperAgent signal handler and bus object");
			busAttachment.unregisterSignalHandler(fromSuperAgentChannel, getNotificationConsumerSignalMethod(logger));
			busAttachment.unregisterBusObject(fromSuperAgentChannel);
			fromSuperAgentChannel = null;
			isSuperAgentFound     = null;
		}
		
		if( fromSuperAgentAnnounce != null ) {
			logger.debug(TAG, "Unregister from Announcement signal handler and bus object");
			busAttachment.unregisterSignalHandler(fromSuperAgentAnnounce, getAnnouncmentSignalMethod(logger));
			busAttachment.unregisterBusObject(fromSuperAgentAnnounce);
			fromSuperAgentAnnounce = null;
		}
		
		if ( fromProducerChannel != null ) {
			logger.debug(TAG, "Unregister from Producer signal handler and bus object");
			busAttachment.unregisterSignalHandler(fromProducerChannel, getNotificationConsumerSignalMethod(logger));
			busAttachment.unregisterBusObject(fromProducerChannel);
			fromProducerChannel = null;
		}
		
		if ( signalReceiverMatchRule != null  ) {
			String currentMatchRule = signalReceiverMatchRule.toString();
			logger.debug(TAG, "Removing signal MatchRule: " + currentMatchRule);
			busAttachment.removeMatch(currentMatchRule);
			signalReceiverMatchRule   = null;
		}
		
		if ( receiverPool != null ) {
			logger.debug(TAG, "Shutting down the Receiver Thread Pool");
			receiverPool.shutdown();
			receiverPool = null;
		}
		
		isReceiverTransportCalled = false;
	}//stopReceiverTransport
	
}//Transport

