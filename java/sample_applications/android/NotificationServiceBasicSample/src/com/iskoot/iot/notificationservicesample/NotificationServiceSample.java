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

package com.iskoot.iot.notificationservicesample;

import java.util.HashMap;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.UUID;

import org.alljoyn.bus.BusAttachment;
import org.alljoyn.bus.alljoyn.DaemonInit;

import android.app.Activity;
import android.content.Context;
import android.os.Bundle;
import android.util.Log;
import android.view.Menu;
import android.view.View;

import com.iskoot.ioe.ns.NotificationMessageType;
import com.iskoot.ioe.ns.NotificationReceiver;
import com.iskoot.ioe.ns.NotificationSender;
import com.iskoot.ioe.ns.NotificationService;
import com.iskoot.ioe.ns.NotificationServiceException;
import com.iskoot.ioe.ns.NotificationServiceFactory;
import com.iskoot.ioe.ns.NotificationText;
import com.iskoot.ioe.ns.RichAudioUrl;

public class NotificationServiceSample extends Activity implements NotificationReceiver {
	private static final String TAG = "ioe" + NotificationServiceSample.class.getSimpleName(); 
	
	/**
	 * Reference to NotificationService
	 */
	private NotificationService nService;
	
	/**
	 * Reference to NotificaionSender
	 */
	private NotificationSender nSender;
	
	/**
	 * Android OS NotificationService args
	 */
	private Map<String, Object> platformArgs;
		
	@Override
	protected void onCreate(Bundle savedInstanceState) {
		super.onCreate(savedInstanceState);
		setContentView(R.layout.activity_notification_service_sample);
		
		//Initialize NotificationService
		try {
			nService = NotificationServiceFactory.createService();
		} catch (NotificationServiceException nse) {
			Log.e(TAG, "Unable to start NotificationService, Error: " + nse.getMessage());
		}
		
		// Set platform args
		platformArgs = new HashMap<String, Object>();
		platformArgs.put(Context.class.getName(), this);
		//platformArgs.put(Context.class.getName(), null);
		
		startSender(false);
		startReceiver();
		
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
		getMenuInflater().inflate(R.menu.activity_notification_service_sample,
				menu);
		return true;
	}
	
	/**
	 * @see com.iskoot.ioe.ns.NotificationReceiver#receive(com.iskoot.ioe.ns.Notification)
	 */
	@Override
	public void receive(com.iskoot.ioe.ns.Notification notification) {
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
	private void startSender(boolean buildAttachment) {
		if ( nService == null ) {
			Log.e(TAG, "NotificationService wasn't initialized");
			return;
		}
		
		try {
			if ( buildAttachment ) {
				//Create my own BusAttachment
				Log.d(TAG, "Create my own attachment");
				System.loadLibrary("alljoyn_java");
				DaemonInit.PrepareDaemon(this);
				BusAttachment myAttachment = new BusAttachment("TestAttachment");
				myAttachment.connect();
				//Set busAttachment to service
				nService.initBus(myAttachment);
			}
			UUID appId = UUID.randomUUID();
			nSender = nService.initSend("4564fdghdf", "DoorChecker", appId, "Freezer", platformArgs);
			
		}//try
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
			
			com.iskoot.ioe.ns.Notification notif = new com.iskoot.ioe.ns.Notification(messageType, text);
			notif.setCustomAttributes(customArgs);
			notif.setRichIconUrl("http://iamaiconurl.com?go=iskoot");
			nSender.send(notif, 600);
			
			text = new LinkedList<NotificationText>();
			text.add(new NotificationText("en", "Fridge is closed"));
			
			notif = new com.iskoot.ioe.ns.Notification(NotificationMessageType.INFO, text);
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
			nService.initReceive(this, platformArgs);
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService receiver failed, Error: " + nse.getMessage());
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
			nService.stopSender();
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
			nService.stopReceiver();
		}
		catch(NotificationServiceException nse) {
			Log.e(TAG, "NotificationService failed to stop receiver, Error: " + nse.getMessage());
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


}
