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

package org.alljoyn.ns.sampleapp;

public enum LangEnum {
	English("en"),
	Hebrew("he"),
	Russian("ru");
	
	/**
	 * Internal name representation
	 */
	public final String INT_NAME; 
	
	/**
	 * Constructor
	 * @param name
	 */
	private LangEnum(String name) {
		INT_NAME = name;
	}
	
	/**
	 * Returns string representation of the enum
	 * @return
	 */
	public static String[] stringValues() {
		LangEnum[] enumValues = LangEnum.values();
		String[] arr = new String [ enumValues.length ];
		int i = 0;
		for (LangEnum le : enumValues ) {
			arr[i] = le.toString();
			++i;
		}
		return  arr;
	}//stringValues
}
