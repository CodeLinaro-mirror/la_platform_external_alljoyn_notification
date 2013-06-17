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

package com.iskoot.ioe.sampleapp;

public enum MessageTypeEnum {
	Emergency("EMERGENCY"),
	Warning("WARNING"),
    Info("INFO");
	
	/**
	 * Internal name representation
	 */
	public final String INT_NAME;
	
	/**
	 * Constructor
	 * @param name
	 */
	private MessageTypeEnum(String name) {
		INT_NAME = name;
	}	

	/**
	 * Returns string representation of the enum
	 * @return
	 */
	public static String[] stringValues() {
		MessageTypeEnum[] enumValues = MessageTypeEnum.values();
		String[] arr = new String [ enumValues.length ];
		int i = 0;
		for (MessageTypeEnum te : enumValues ) {
			arr[i] = te.toString();
			++i;
		}
		return  arr;
	}//stringValues

}
