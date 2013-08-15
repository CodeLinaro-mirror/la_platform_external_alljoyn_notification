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

#include "aj_target.h"
#include "aj_status.h"
#include <stdlib.h>
#include "alljoyn/notification/NotificationConsumer.h"
#include "alljoyn/notification/ConsumerSample.h"
#include "alljoyn/notification/consumer_sample_util.h"

/**
 * A function that allows us to enter InputMode
 */
void Consumer_SetupEnv(int8_t* superAgentMode)
{
    uint8_t inputMode = 0;
    char* value = getenv("INPUT_MODE");
    if (value)
        inputMode = atoi(value);
    if (inputMode) {
        char buf[1024];
        AJ_Printf("Please enter 1 if you want to run in SuperAgentMode. default is 0\n");
        if (AJ_GetLine(buf, 1024, stdin) != NULL) {
            if (strlen(buf)) {
                *superAgentMode = atoi(buf);
            }
        }

    }
}

