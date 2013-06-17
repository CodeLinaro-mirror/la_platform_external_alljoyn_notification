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
import android.util.Log;

import com.iskoot.ioe.ns.commons.GenericLogger;


public class MyLogger implements GenericLogger {
	private static final String MYTAG = "ioeSample: " + MyLogger.class.getSimpleName();
	@Override
	public void debug(String TAG, String msg) {
		// TODO Auto-generated method stub
		Log.d(MYTAG, msg);
	}

	@Override
	public void info(String TAG, String msg) {
		Log.i(MYTAG, msg);
	}

	@Override
	public void warn(String TAG, String msg) {
		Log.w(MYTAG, msg);
	}

	@Override
	public void error(String TAG, String msg) {
		Log.e(MYTAG, msg);
	}

	@Override
	public void fatal(String TAG, String msg) {
		Log.wtf(MYTAG, msg);
	}

}
