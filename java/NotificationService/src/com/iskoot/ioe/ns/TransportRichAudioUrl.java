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

import org.alljoyn.bus.annotation.Position;

/* 
 * The utility class used to wrap NotificationText object into format of TransportNotificationText that 
 * is sent over AJ network
 */
public class TransportRichAudioUrl {
	
	/**
	 * Text language
	 */
	@Position(0)
	public String language;
	
	/**
	 * Message text
	 */
	@Position(1)
	public String url;

	/**
	 * Constructor
	 */
	public TransportRichAudioUrl() {}
	
	/**
	 * Constructor
	 * @param language
	 * @param url
	 */
	public TransportRichAudioUrl(String language, String url) {
		this.language = language;
		this.url      = url;
	}

	/**
	 * Creates object of TransportNotificationText from NotificationText object
	 * @param richAudioUrl reference to TransportRichAudioUrl object
	 * @return TransportRichAudioUrl
	 */
	public static TransportRichAudioUrl buildInstance(RichAudioUrl richAudioUrl) {
		return new TransportRichAudioUrl(richAudioUrl.getLanguage(),
		     							 richAudioUrl.getUrl()
		);		
	}//buildInstance

}
