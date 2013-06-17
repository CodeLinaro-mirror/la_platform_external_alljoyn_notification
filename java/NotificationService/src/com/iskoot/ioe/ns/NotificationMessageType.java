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

/**
 * Notification message types
 */
public enum NotificationMessageType {
	EMERGENCY ((short)0), 
	WARNING((short)1), 
	INFO((short)2);
	
	/**
	 * Type Id
	 */
	private short typeId;
	
	/**
	 * Constructor
	 * @param typeId
	 */
	private NotificationMessageType(short typeId) {
		this.typeId = typeId;
	}
	
	/**
	 * @return Returns type id
	 */
	public short getTypeId() {
		return typeId;
	}
	
	/**
	 * Search for message type with the given Id.
	 * If not found returns NULL
	 * @param msgTypeId type id
	 * @return Notification message type
	 */
	public static NotificationMessageType getMsgTypeById(short msgTypeId) {
		NotificationMessageType retType = null;
		for (NotificationMessageType type : NotificationMessageType.values()) {
			if ( msgTypeId == type.getTypeId() ) {
				retType = type;
				break;
			}
		}
		return retType;
	}//getMsgTypeById
}
