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

package org.alljoyn.ns;

import org.alljoyn.bus.annotation.Position;

/* 
 * The utility class used to wrap RichAudioObjPath object into format of TransportRichAudioObjPath that 
 * is sent over AJ network
 */
public class TransportRichAudioObjPath {
	
	/**
	 * Obj Path language
	 */
	@Position(0)
	public String language;
	
	/**
	 * Audio object path
	 */
	@Position(1)
	public String objPath;

	/**
	 * Constructor
	 */
	public TransportRichAudioObjPath() {
	}
	
	/**
	 * Constructor
	 * @param language
	 * @param objPath
	 */
	public TransportRichAudioObjPath(String language, String objPath) {
		this.language  = language;
		this.objPath   = objPath;
	}

	/**
	 * Creates object of TransportRichAudioObjPath from RichAudioObjPath object
	 * @param richAudioObjPath reference to TransportRichAudioObjPath object
	 * @return TransportRichAudioObjPath
	 */
	public static TransportRichAudioObjPath buildInstance(RichAudioObjPath richAudioObjPath) {
		return new TransportRichAudioObjPath(richAudioObjPath.getLanguage(),
		     							 richAudioObjPath.getObjPath()
		);		
	}//buildInstance

}

