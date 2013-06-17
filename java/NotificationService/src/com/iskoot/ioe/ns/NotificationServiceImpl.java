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

import java.util.Map;
import java.util.UUID;

import org.alljoyn.bus.BusAttachment;

import com.iskoot.ioe.ns.commons.GenericLogger;
import com.iskoot.ioe.ns.commons.NativePlatform;
import com.iskoot.ioe.ns.commons.NativePlatformFactory;
import com.iskoot.ioe.ns.commons.NativePlatformFactoryException;

/**
 * NotificationServiceImpl. Creates object of the NotificationServiceImpl class
 */
class NotificationServiceImpl implements NotificationService {
	private static final String TAG = "ioe" + NotificationServiceImpl.class.getSimpleName();
	
	/**
	 * Reference to transport object
	 */
	private Transport transport;
	
	/**
	 * Reference to native platform object
	 */
	private NativePlatform nativePlatform;
	
	/**
	 * Constructor
	 * @throws NotificationServiceException if a malfunction occurred on building NotificationService
	 */
	public NotificationServiceImpl() throws NotificationServiceException {
		try {
			nativePlatform       = NativePlatformFactory.getPlatformObject();
			GenericLogger logger = nativePlatform.getNativeLogger();
			logger.info(TAG,  "Notification Service created");
			transport = Transport.getInstance();
		} catch (NativePlatformFactoryException npfe) {
			throw new NotificationServiceException("Failed to create Notification Service: " + npfe.getMessage());			
		} catch (Exception e) {
			throw new NotificationServiceException("Failed to create Notification Service: General Error");
		}
	}//constructor

	/**
	 * @see com.iskoot.ioe.ns.NotificationService#initBus(org.alljoyn.bus.BusAttachment)
	 */
	@Override
	public void initBus(BusAttachment busAttachment) throws NotificationServiceException {
		transport.setBusAttachment(busAttachment);
	}
	
	/**
	 * @see com.iskoot.ioe.ns.NotificationService#initSend(java.lang.String, java.lang.String, java.lang.String, java.util.Map)
	 */
	@Override
	public NotificationSender initSend(String deviceId, String deviceName, UUID appId, String appName, Map<String, Object> platformArgs) throws NotificationServiceException {
		GenericLogger logger = nativePlatform.getNativeLogger();
		
		if ( appId == null || "".equals(appId) ) {
			logger.error(TAG, "The appId must be set");
			throw new NotificationServiceException("appId must be set");
		}
		if ( appName == null || "".equals(appName) ) {
			logger.error(TAG, "The appName must be set");
			throw new NotificationServiceException("appName must be set");
		}	
		
		if ( deviceId == null || "".equals(deviceId) ) {
			logger.error(TAG, "The deviceId must be set");
			throw new NotificationServiceException("uniqueId must be set");
		}
		if ( deviceName == null || "".equals(deviceName) ) {
			logger.error(TAG, "The deviceName must be set");
			throw new NotificationServiceException("deviceName must be set");
		}	
		
			
		logger.debug(TAG, "Init Send invoked, calling Transport");
		boolean transportStartRes = transport.startSenderTransport(platformArgs);
		if ( !transportStartRes ){
			throw new NotificationServiceException("Failed to start Notification Service");
		}
		
		logger.debug(TAG, "Creating and returning NotificationSender");
		return new NotificationSenderImpl(deviceId, deviceName,appId, appName);
	}//initSend
	
	/**
	 * @see com.iskoot.ioe.ns.NotificationService#initReceive(com.iskoot.ioe.ns.NotificationReceiver)
	 */
	@Override
	public void initReceive(NotificationReceiver receiver, Map<String, Object> platformArgs) throws NotificationServiceException {
		GenericLogger logger = nativePlatform.getNativeLogger();
		logger.debug(TAG, "Init Receive called, calling Transport");
		if ( receiver == null ) {
			throw new NotificationServiceException("NotificationReceiver interface should be implemented in order to receive notifications, received null pointer");
		}
		transport.setNotificationReceiver(receiver);
		boolean transportStartRes = transport.startReceiverTransport(platformArgs);
		if ( !transportStartRes ){
			throw new NotificationServiceException("Failed to start Notification Service");
		}
	}//initReceive

	/**
	 * @see com.iskoot.ioe.ns.NotificationService#setLogger(com.iskoot.ioe.ns.commons.GenericLogger)
	 */
	@Override
	public void setLogger(GenericLogger logger) {
		if ( logger == null ) {
			throw new NullPointerException("Provided logger is NULL");
		}
		nativePlatform.setNativeLogger(logger);
	}//setLogger

	/**
	 * @see com.iskoot.ioe.ns.NotificationService#shutdown()
	 */
	@Override
	public void shutdown() throws NotificationServiceException {
		transport.shutdown();
	}//shutdown

	/**
	 * @see com.iskoot.ioe.ns.NotificationService#stopSender()
	 */
	@Override
	public void stopSender() throws NotificationServiceException {
		transport.stopSender();
	}//stopSender

	/**
	 * @see com.iskoot.ioe.ns.NotificationService#stopReceiver()
	 */
	@Override
	public void stopReceiver() throws NotificationServiceException {
		transport.stopReceiver();
	}//stopReceiver

	
}//NotificationServiceImpl
