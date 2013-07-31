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

// _GNU_SOURCE for asprintf (see man asprintf)
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdlib.h>
#include "aj_target.h"
#include "aj_status.h"
#include "aj_debug.h"
#include "alljoyn/notification/ProducerSample.h"
#include "alljoyn/notification/producer_sample_util.h"

#define BUF_SIZE 500
#define TTL_MIN 30
#define TTL_MAX 43200
#define MAX_MSG 5

struct keyValue texts[100];
struct keyValue customAttributes[100];
char richIconUrl[BUF_SIZE] = "";
struct keyValue richAudioUrls[100];
char iconObjectPath[BUF_SIZE] = "";
char audioObjectPath[BUF_SIZE] = "";
char controlPanelServiceObjectPath[BUF_SIZE] = "";

/**
 * A function that allows us to enter QAMode
 */
char*NS_GetLine(char*str, size_t num, void*fp)
{
    char*p = fgets(str, num, fp);

    if (p != NULL) {
        size_t last = strlen(str) - 1;
        if (str[last] == '\n') {
            str[last] = '\0';
        } else {
            while (1) {
                char tmp[num + 1];
                char*t = fgets(tmp, num, fp);
                if (t == NULL)
                    return t;
                size_t end = strlen(tmp) - 1;
                if (tmp[end] == '\n')
                    break;
            }
        }
    }
    return p;
}

void Producer_SetupEnv(int8_t* inputMode)
{
    char* value = getenv("INPUT_MODE");
    if (value)
        *inputMode = atoi(value);
}

void FreeNotification()
{
    int8_t i;

    for (i = 0; i < MAX_MSG; i++) {
        free((char*)texts[i].key);
        free((char*)texts[i].value);
    }

    for (i = 0; i < MAX_MSG; i++) {
        free((char*)customAttributes[i].key);
        free((char*)customAttributes[i].value);
    }

    for (i = 0; i < MAX_MSG; i++) {
        free((char*)richAudioUrls[i].key);
        free((char*)richAudioUrls[i].value);
    }
}

void GetNotificationFromUser()
{
    notificaiton notificaitonContent;
    char buf[BUF_SIZE];
    uint16_t messageType = 0;
    int8_t i;

    notificaitonContent.numCustomAttributes = 0;
    notificaitonContent.numTexts = 1;
    notificaitonContent.numAudioUrls = 0;
    notificaitonContent.ttl = TTL_MIN;

    printf("Please enter the messageType.\n");
    printf("Empty string or invalid input will default to 0\n");
    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf)) {
            notificaitonContent.messageType = atoi(buf);
            char stringType[8];
            sprintf(stringType, "%d", notificaitonContent.messageType);
            if (!(strcmp(buf, stringType) == 0)) {             //they do not match, it is not int
                printf("Message Type is not an integer value. Defaulting to 0\n");
                notificaitonContent.messageType = 0;
            }
        }
    }

    printf("Please enter the number of languages you wish to send the message in. Maximum %d\n", MAX_MSG);
    printf("Empty string or invalid data will default to 1\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf)) {
            notificaitonContent.numTexts = atoi(buf);
            if (notificaitonContent.numTexts < 1 || notificaitonContent.numTexts > MAX_MSG)
                notificaitonContent.numTexts = 1;
        }
    }

<<<<<<< HEAD
    for (i = 0; i < notificaitonContent.numTexts; i++) {
        char *lang = NULL;
        char *msg = NULL;
=======
    for (i = 0; i < numMessages; i++) {
        char*lang = NULL;
        char*msg = NULL;
>>>>>>> c0870fd7dc366937def4e18b5c1dc492ee3322e4

        printf("Please enter the message's language %d. Max 499 characters, Empty string acceptable\n", i + 1);

        if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
            if (strlen(buf))
                strcpy(lang, buf);
        }

        printf("Please enter the message's text in language %d. Max 499 characters, Empty string acceptable\n", i + 1);

        if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
            if (strlen(buf))
                strcpy(msg, buf);
        }
        asprintf((char**)&texts[i].key, "%s", lang);
        asprintf((char**)&texts[i].value, "%s", msg);
    }
    notificaitonContent.texts = texts;

    printf("Please enter the number of Custom Attributes you wish to send. Maximum %d\n", MAX_MSG);
    printf("Empty string or invalid data will default to 0\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf)) {
            notificaitonContent.numCustomAttributes = atoi(buf);
            if (notificaitonContent.numCustomAttributes > MAX_MSG)
                notificaitonContent.numCustomAttributes = 0;
        }
    }

    for (i = 0; i < notificaitonContent.numCustomAttributes; i++) {
        char key[BUF_SIZE] = "";
        char val[BUF_SIZE] = "";

        printf("Please enter the Custom Attribute key. Max 499 characters, Empty string acceptable\n");

        if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
            if (strlen(buf))
                strcpy(key, buf);
        }

        printf("Please enter the Custom Attribute value. Max 499 characters, Empty string acceptable\n");

        if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
            if (strlen(buf))
                strcpy(val, buf);
        }
        asprintf((char**)&customAttributes[i].key, "%s", key);
        asprintf((char**)&customAttributes[i].value, "%s", val);
    }
    notificaitonContent.customAttributes = customAttributes;

    printf("Please enter the ttl.\n");
    printf("Empty string input will default to 30\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf)) {
            notificaitonContent.ttl = atoi(buf);
        }
    }

    printf("Please enter an optional rich icon url. Max 499 characters.\n");
    printf("Empty string will default to not setting this value\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf))
            strcpy(richIconUrl, buf);
    }
    notificaitonContent.richIconUrl = richIconUrl;

    printf("Please enter the number of rich audio urls you wish to send. Maximum %d\n", MAX_MSG);
    printf("Empty string or invalid data will default to 0\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf)) {
            notificaitonContent.numAudioUrls = atoi(buf);
            if (notificaitonContent.numAudioUrls > MAX_MSG)
                notificaitonContent.numAudioUrls = 0;
        }
    }


    for (i = 0; i < notificaitonContent.numAudioUrls; i++) {
        char lang[1024] = "en";
        char url[1024] = "http://myAudioUrl.wv";

        printf("Please enter the url's language %d. Max 499 characters, Empty string acceptable\n", i + 1);

        if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
            if (strlen(buf))
                strcpy(lang, buf);
        }

        printf("Please enter the url in language %d. Max 499 characters, Empty string acceptable\n", i + 1);

        if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
            if (strlen(buf))
                strcpy(url, buf);
        }
        asprintf((char**)&richAudioUrls[i].key, "%s", lang);
        asprintf((char**)&richAudioUrls[i].value, "%s", url);
    }
    notificaitonContent.richAudioUrls = richAudioUrls;

    printf("Please enter an optional icon object path. Max 499 characters.\n");
    printf("Empty string will default to not setting this value\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf))
            strcpy(iconObjectPath, buf);
    }
    notificaitonContent.iconObjectPath = iconObjectPath;

    printf("Please enter an optional audio object path. Max 499 characters.\n");
    printf("Empty string will default to not setting this value\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf))
            strcpy(audioObjectPath, buf);
    }
    notificaitonContent.audioObjectPath = audioObjectPath;

    printf("Please enter an optional control panel service object path. Max 499 characters.\n");
    printf("Empty string will default to not setting this value\n");

    if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
        if (strlen(buf))
            strcpy(controlPanelServiceObjectPath, buf);
    }
    notificaitonContent.controlPanelServiceObjectPath = controlPanelServiceObjectPath;

    SetNotification(&notificaitonContent);
}

void PossiblyDeleteNotification(uint16_t isMessageTime)
{
    if (isMessageTime == 1) {
        uint16_t delMsgType;
        char buf[BUF_SIZE];
        printf("Please enter 0-2 to select message type you want to delete.\n");
        printf("Empty string or invalid input will default to not sending delete message\n");

        if (NS_GetLine(buf, BUF_SIZE, stdin) != NULL) {
            if (strlen(buf)) {
                AJ_Status status = AJ_OK;
                delMsgType = atoi(buf);
                status = DeleteLastMsg(delMsgType);
                printf("Delete Last Message Type: %d returned: '%s'\n\n", delMsgType, AJ_StatusText(status));
            }
        }
    }
}
