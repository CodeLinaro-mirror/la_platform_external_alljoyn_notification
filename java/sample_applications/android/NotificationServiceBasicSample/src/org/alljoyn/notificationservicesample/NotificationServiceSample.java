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

package org.alljoyn.notificationservicesample;

import java.util.HashMap;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;

import org.alljoyn.about.AboutKeys;
import org.alljoyn.about.AboutServiceImpl;
import org.alljoyn.bus.BusAttachment;
import org.alljoyn.bus.PasswordManager;
import org.alljoyn.bus.SessionOpts;
import org.alljoyn.bus.Status;
import org.alljoyn.bus.alljoyn.DaemonInit;
import org.alljoyn.ns.NotificationMessageType;
import org.alljoyn.ns.NotificationReceiver;
import org.alljoyn.ns.NotificationSender;
import org.alljoyn.ns.NotificationService;
import org.alljoyn.ns.NotificationServiceException;
import org.alljoyn.ns.NotificationText;
import org.alljoyn.ns.RichAudioUrl;
import org.alljoyn.services.android.storage.Property;
import org.alljoyn.services.android.storage.PropertyStoreImpl;
import org.alljoyn.services.common.PropertyStore;
import org.alljoyn.services.common.PropertyStore.Filter;
import org.alljoyn.services.common.PropertyStoreException;

import android.app.Activity;
import android.os.Bundle;
import android.util.Log;
import android.view.Menu;
import android.view.View;

public class NotificationServiceSample extends Activity implements NotificationReceiver {
	private static final String TAG = "ioe" + NotificationServiceSample.class.getSimpleName(); 

	static {
		System.loadLibrary("alljoyn_java");
	}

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
	 * The daemon authentication method
	 */
	private static final String DAEMON_AUTH                 = "ALLJOYN_PIN_KEYX";
	
	private static final String DAEMON_PWD                  = "000000";
	
	/**
	 * The {@link BusAttachment} to be used by the {@link NotificationService}
	 */
	private BusAttachment bus;
	
	/**
	 * Reference to NotificationService
	 */
	private NotificationService nService;
	
	/**
	 * Reference to NotificaionSender
	 */
	private NotificationSender nSender;
	
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.activity_notification_service_sample);
		
		//Initialize NotificationService
		nService = NotificationService.getInstance();
		try {
			prepareAJ();
		} catch (NotificationServiceException nse) {
			Log.e(TAG, "Failed to initialize AllJoyn, Error: '" + nse.getMessage() + "'");
			return;
		}
		
		startSender();
		startReceiver();
		startSender();
		
		send(NotificationMessageType.EMERGENCY);
		
		//Log.d(TAG, "Before start receiver");
		//startReceiver();
		//Log.d(TAG, "After start receiver");
		
		//Log.d(TAG, "Before stop receiver");
		//stopReceiver();
		//Log.d(TAG, "After stop receiver");
		
		//Log.d(TAG, "Before shutting down");
		//shutdown();
		//Log.d(TAG, "After shutting down");

		//		stopSender();
	}//onCreate

	@Override
	public boolean onCreateOptionsMenu(Menu menu) {
		// Inflate the menu; this adds items to the action bar if it is present.
		getMenuInflater().inflate(R.menu.activity_notification_service_sample, menu);
		return true;
	}
	
	/**
	 * @see org.alljoyn.ns.NotificationReceiver#receive(org.alljoyn.ns.Notification)
	 */
	@Override
	public void receive(org.alljoyn.ns.Notification notification) {
		Log.d(TAG, "Notification of priority: '" + notification.getMessageType() + "' Received !!! ");
		Log.d(TAG, "Messages:"); 
		for ( NotificationText nt : notification.getText() ) {
			Log.d(TAG, "Lang: " + nt.getLanguage() + " Text: " + nt.getText());
		}
		
		Log.d(TAG, "CustpmAvPairs: ");
		for (String key : notification.getCustomAttributes().keySet() ) { 
			Log.d(TAG, "Key: '" + key + "' Value: '" + notification.getCustomAttributes().get(key) );
		}
		
		Log.d(TAG,"Message id: '" + notification.getMessageId() + "' App id: '" + notification.getAppId().toString() + "'" );
		
		if (notification.getRichIconUrl() != null){
			Log.d(TAG, "Rich icon URL: '" + notification.getRichIconUrl() +"'");
		}
		
		if (notification.getRichAudioUrl() != null){
			for ( RichAudioUrl au : notification.getRichAudioUrl() ) {
				Log.d(TAG, "Rich audio URL: '" + au.getUrl() + "' lang: '"+ au.getLanguage() + "'");
			}	
		} 
		
	}//receive
	
	/**
	 * Event handler invoked when delete button is pressed
	 * @param view
	 */
	public void deleteNotification(View view){
		Log.d(TAG,"deleteNotification was clicked");
		try {
		    nSender.deleteLastMsg(NotificationMessageType.EMERGENCY);
		}
		catch (NotificationServiceException ne) {
			Log.d(TAG,"delete message failed");
		}
	}//deleteNotification
	
	/**
	 * Starts sender functionality
	 * @param buildAttachment TRUE whether to build my own bus attachment
	 */
	private void startSender() {
		if ( nService == null ) {
			Log.e(TAG, "NotificationService wasn't initialized");
			return;
		}
		
		try {
			
			//////start about 
			Map<String, Object> config      = new HashMap<String, Object>();
			PropertyStoreImpl propertyStore = new PropertyStoreImpl(this);
			propertyStore.readAll(Property.NO_LANGUAGE, Filter.READ, config);
			
			String deviceName = (String)config.get(AboutKeys.ABOUT_DEVICE_NAME);
	   	    if ( deviceName == null || deviceName.length() == 0 ) {
	   	    	propertyStore.setValue(AboutKeys.ABOUT_DEVICE_NAME, "DoorChecker", Property.NO_LANGUAGE);
	   	    }
	   	    
	   	    String appName    = (String)config.get(AboutKeys.ABOUT_APP_NAME); 
	   	    if ( appName == null || appName.length() == 0 ) {
		        propertyStore.setValue(AboutKeys.ABOUT_APP_NAME, "Freezer" , Property.NO_LANGUAGE);
	   	    }
			
			nSender = nService.initSend(bus, propertyStore);
		}//try
		catch(PropertyStoreException pse) {
			Log.e(TAG, "Failed to store settings in the PropertyStore, Error: '" + pse.getMessage() + "'");
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService sender failed, Error: " + nse.getMessage());
		}
	}//startSender

	/**
	 * Sends predefined messages
	 * @param For what kind of priority to send the message
	 */
	private void send(NotificationMessageType messageType) {
		if ( nSender == null ) {
			Log.e(TAG, "Notificaiton sender is undefined");
			return;
		}
		try {
			List<NotificationText> text = new LinkedList<NotificationText>();
			text.add(new NotificationText("en", "Fridge is open"));
			text.add(new NotificationText("he", "המקרר פתוח"));
					
			Map<String, String> customArgs = new HashMap<String, String>();
			customArgs.put("color", "red");
			customArgs.put("font", "bold");
			customArgs.put("", "");
			
			List<RichAudioUrl> audioUrl = new LinkedList<RichAudioUrl>();
			audioUrl.add(new RichAudioUrl("en", "http://iamaaudiourl.com?lang=en"));
			audioUrl.add(new RichAudioUrl("he", "http://iamaaudiourl.com?lang=he"));
			
			org.alljoyn.ns.Notification notif = new org.alljoyn.ns.Notification(messageType, text);
			notif.setCustomAttributes(customArgs);
			notif.setRichIconUrl("http://iamaiconurl.com?go=iskoot");
			nSender.send(notif, 600);
			
			text = new LinkedList<NotificationText>();
			text.add(new NotificationText("en", "Fridge is closed"));
			
			notif = new org.alljoyn.ns.Notification(NotificationMessageType.INFO, text);
			notif.setCustomAttributes(customArgs);
			notif.setRichAudioUrl(audioUrl);
			nSender.send(notif, 600);
			
			//RichNotificationContainer richNotCont = new RichNotificationContainer("/fakePath", (short)123, nService.getBusAttachment().getUniqueName(), RichNotificationType.ICON);		
			//nSender.send(messageType, text, 40, customArgs, richNotCont);
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService sending failed, Error: " + nse.getMessage());
		}
	}//send
	
	/**
	 * Starts receiver functionality
	 */
	private void startReceiver() {
		if ( nService == null ) {
			Log.e(TAG, "NotificationService wasn't initialized");
			return;
		}
		try {
			AboutServiceImpl.getInstance().startAboutClient(bus);
			nService.initReceive(bus, this);
			bus.addMatch("sessionless='t',type='error'");
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService receiver failed, Error: " + nse.getMessage());
		}
		catch(Exception e) {
			Log.e(TAG, "Unexpected error occurred, failed to start a NotificationReceiver");
		}
	}//startReceiver
	
	/**
	 * Stops sender sender service 
	 */
	private void stopSender() {
		if ( nService == null ) {
			Log.e(TAG, "NotificationService wasn't initialized");
			return;
		}
		try {
			nService.shutdownSender();
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService failed to stop sender, Error: " + nse.getMessage());
		}
	}//stopSender
	
	/**
	 * Stops receiver service
	 */
	private void stopReceiver() {
		if ( nService == null ) {
			Log.e(TAG, "NotificationService wasn't initialized");
			return;
		}
		
		try {
			nService.shutdownReceiver();
			AboutServiceImpl.getInstance().stopAboutClient();
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService failed to stop receiver, Error: " + nse.getMessage());
		}
		catch(Exception e) {
			Log.e(TAG, "Unexpected error occurred, failed to stop the NotificationReceiver");
		}
	}//stopReceiver
	
	/**
	 * Shutdown notification service
	 */
	private void shutdown() {
		if ( nService == null ) {
			Log.e(TAG, "NotificationService wasn't initialized");
			return;
		}
		try {
			nService.shutdown();
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService failed to shutdown, Error: " + nse.getMessage());
		}
	}//shutdown


	//============================================//
	
	/**
	 * Performs all the preparation before starting the service 
	 */
	private void prepareAJ() throws NotificationServiceException {
		//Create my own BusAttachment
		DaemonInit.PrepareDaemon(this);
		
		Log.d(TAG, "Create the BusAttachment");
		bus = new BusAttachment("NotificationService", BusAttachment.RemoteMessage.Receive);
		
		//TODO redesigning - remove log rows
		//busAttachment.setDaemonDebug("ALL", 7);
		//busAttachment.setLogLevels("ALLJOYN=7");
		//busAttachment.setLogLevels("ALL=7");
		//busAttachment.useOSLogging(true);
		
		//setting the password for the daemon to allow thin clients to connect
		Log.d(TAG, "Setting daemon password");
		Status pasStatus = PasswordManager.setCredentials(DAEMON_AUTH, DAEMON_PWD);
		
		if ( pasStatus != Status.OK ) {
			Log.e(TAG, "Failed to set password for daemon, Error: " + pasStatus);
		}
		
		Status conStatus = bus.connect(); 
		if ( conStatus != Status.OK ) {
			Log.e(TAG, "Failed connect to bus, Error: '" + conStatus + "'");
			throw new NotificationServiceException("Failed connect to bus, Error: '" + conStatus + "'");
		}
		
		//Advertise the daemon so that the thin client can find it
		advertiseDaemon();
	}//prepareAJ

    /**
	 * Advertise the daemon so that the thin client can find it
	 * @param logger
	 */
   private void advertiseDaemon() throws NotificationServiceException {
	   //request the name	
       int flag = BusAttachment.ALLJOYN_REQUESTNAME_FLAG_DO_NOT_QUEUE;
	   Status reqStatus = bus.requestName(DAEMON_NAME, flag);
	    if (reqStatus == Status.OK) {
		    //advertise the name with a quite prefix for TC to find it
			Status adStatus = bus.advertiseName(DAEMON_QUIET_PREFIX + DAEMON_NAME, SessionOpts.TRANSPORT_ANY);
			if (adStatus != Status.OK){
				bus.releaseName(DAEMON_NAME);
				Log.e(TAG, "Failed to advertise daemon name " + DAEMON_NAME + ", Error: '" + adStatus + "'");
				throw new NotificationServiceException("Failed to advertise daemon name '" + DAEMON_NAME + "', Error: '" + adStatus + "'");
			}
			else{
				Log.d(TAG, "Succefully advertised daemon name " + DAEMON_NAME);
			}
		}	
	}//advertiseDaemon
}
