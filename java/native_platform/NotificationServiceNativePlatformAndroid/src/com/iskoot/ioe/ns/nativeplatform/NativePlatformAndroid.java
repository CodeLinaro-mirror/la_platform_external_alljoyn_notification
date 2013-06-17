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

package com.iskoot.ioe.ns.nativeplatform;

import java.util.Map;

import org.alljoyn.bus.alljoyn.DaemonInit;

import android.content.Context;

import com.iskoot.ioe.ns.commons.NativePlatformAbstrImpl;
import com.iskoot.ioe.ns.commons.NativePlatformFactoryException;

public class NativePlatformAndroid extends NativePlatformAbstrImpl {
	private static final String TAG = "ioe" + NativePlatformAndroid.class.getSimpleName();
	
	/**
	 * Constructor
	 */
	public NativePlatformAndroid() {
		super();
	}

	/**
	 * @see com.iskoot.ioe.ns.commons.NativePlatformAbstrImpl#createLogger()
	 */
	@Override
	protected void createLogger() {
		logger = new AndroidLogger();
	}//createLogger
	
	/**
	 * Checks whether need to load AJ native library.
	 * If TRUE loads the library and call AJ DaemonInit command
	 * <br>
	 * @see com.iskoot.ioe.ns.commons.NativePlatform#performInitialSettings(java.util.Map, boolean)
	 */
	@Override
	public void performInitialSettings(Map<String, Object> platformArgs, boolean isNeedLoadLib) throws NativePlatformFactoryException {
		logger.info(TAG, "Starting to perform initial settings");
		
		if ( !isNeedLoadLib(isNeedLoadLib) ) {
			logger.info(TAG, "Native AJ library already loaded. No need to load again");
			return;
		}
		
		logger.debug(TAG, "Loading AJ library");
		try {
			System.loadLibrary("alljoyn_java");
			logger.info(TAG, "Succeeded to load AJ library");
		}
		catch (Exception e) {
			logger.error(TAG, "Failed to load AllJoyn native library");
			throw new NativePlatformFactoryException("Failed to load AllJoyn native library for Android");
		}
		// The library was loaded, set the flag to TRUE
		isLibLoaded = true;
	
		//Perform DaemonInit only if we loaded our own AJ native library
		//because if the library was already loaded by third party developer we don't want to interrupt with his daemon
		
		//Check whether we received Android context
		String contextClassName = Context.class.getName();
		if ( platformArgs == null || !platformArgs.containsKey(contextClassName) )  {
			logger.error(TAG, "platformArgs either null or doesn't contain the expected key: '" + contextClassName + "'");
			throw new NativePlatformFactoryException("Platform args wasn't provided or doesn't contain expected key of: '" + contextClassName + "'");
		}

		logger.debug(TAG, "Checking whether received a Context object as expected");
		Object argValue = platformArgs.get(contextClassName);
		if ( !(argValue instanceof Context) ) {
			logger.error(TAG, "The received object is not instanceof Context object");
			throw new NativePlatformFactoryException("Expected to receive Android Context object");
		}
		
		logger.info(TAG, "Calling AJ DaemonInit.PrepareDaemon");
		DaemonInit.PrepareDaemon((Context)argValue);
	}//performInitialSettings

}
