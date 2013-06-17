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

public enum ColorsEnum {
	Red("#F40303"),
	Green("#04D21C"),
	Blue("#0415D2");
	
	/**
	 * Internal name representation
	 */
	public final String INT_NAME;
	
	/**
	 * Constructor
	 * @param name
	 */
	private ColorsEnum(String name) {
		INT_NAME = name;
	}

	/**
	 * Returns string representation of the enum
	 * @return
	 */
	public static String[] stringValues() {
		ColorsEnum[] enumValues = ColorsEnum.values();
		String[] arr = new String [ enumValues.length ];
		int i = 0;
		for (ColorsEnum ce : enumValues ) {
			arr[i] = ce.toString();
			++i;
		}
		return  arr;
	}//stringValues


}
