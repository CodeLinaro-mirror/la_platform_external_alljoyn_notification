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

package com.iskoot.ioe.ns.commons;

import java.util.Map;

public interface NativePlatform {
	
	/**
	 * Used to perform initial settings for NativePlatform dependent object
	 * @param platformArgs Map: Key is a fully qualified class name as returned by Class.getName(); 
	 * <br>Value is an Object expected for the platform OS.
	 * <br><br>
	 * <b>For example:</b> <br>
	 * For Android provide as key "android.content.Context" and "Context" object as a value
	 * <br>
	 * @param isNeedLoadLib Flag whether we need to load the AJ notive code library
	 * @throws NativePlatformFactoryException if failed to perform the native platform relevant settings
	 */
	public void performInitialSettings(Map<String, Object> platformArgs, boolean isNeedLoadLib) throws NativePlatformFactoryException;
	
	/**
	 * Returns reference to GenericLogger object
	 * @return
	 */
	public GenericLogger getNativeLogger();
	
	/**
	 * Set a GenericLogger object
	 * @param logger
	 */
	public void setNativeLogger(GenericLogger logger);
}
