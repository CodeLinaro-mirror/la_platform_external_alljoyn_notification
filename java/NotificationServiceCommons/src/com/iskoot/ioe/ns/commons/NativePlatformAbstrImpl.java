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

public abstract class NativePlatformAbstrImpl implements NativePlatform {
	/**
	 * If true no need to load native AJ library again
	 */
	protected static boolean isLibLoaded;
	
	/**
	 * Reference to logger
	 */
	protected GenericLogger logger; 
	
	/**
	 * Constructor
	 */
	public NativePlatformAbstrImpl() {
		createLogger();
	}

	/**
	 * Creates and set logger object
	 */
	protected abstract void createLogger();
	
	/**
	 * Check whether we need to load the native AJ library. 
	 * If the library wasn't loaded before and we requested to load it
	 * @param isNeedLoadLib 
	 * @return TRUE if need to load native AJ library otherwise FALSE
	 */
	protected boolean isNeedLoadLib(boolean isNeedLoadLib) {
		if ( !isLibLoaded && isNeedLoadLib ) {
			return true;
		}
		else {
			return false;
		}
	}//isNeedLoadLib

	/**
	 * @see com.iskoot.ioe.ns.commons.NativePlatform#getNativeLogger()
	 */
	@Override
	public GenericLogger getNativeLogger() {
		return logger;
	}

	/**
	 * @see com.iskoot.ioe.ns.commons.NativePlatform#setNativeLogger(com.iskoot.ioe.ns.commons.GenericLogger)
	 */
	@Override
	public void setNativeLogger(GenericLogger logger) {
		this.logger = logger;
	}
}
