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

public class NativePlatformFactoryException extends Exception {

	/**
	 * Serializable id
	 */
	private static final long serialVersionUID = 8554726459608620712L;

	public NativePlatformFactoryException() {
		super();
	}

	public NativePlatformFactoryException(String message, Throwable throwable) {
		super(message, throwable);
	}

	public NativePlatformFactoryException(String message) {
		super(message);
	}

	public NativePlatformFactoryException(Throwable throwable) {
		super(throwable);
	}
	
}
