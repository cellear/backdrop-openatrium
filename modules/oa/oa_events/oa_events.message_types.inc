<?php
/**
 * @file
 * Default message type of Open Atrium Events.
 *
 * Backdrop port: was in oa_events.features.inc (D7 Features export). Message
 * types stay exportable entities (Entity Plus), see message/PORTING.md.
 */

/**
 * Implements hook_default_message_type().
 */
function oa_events_default_message_type() {
  $items = array();
  $items['oa_event_notification'] = entity_import('message_type', '{
    "name" : "oa_event_notification",
    "description" : "Event Reminders",
    "argument_keys" : [],
    "argument" : [],
    "category" : "message_type",
    "data" : {
      "token options" : { "clear" : 1 },
      "purge" : { "override" : 0, "enabled" : 0, "quota" : "", "days" : "" }
    },
    "language" : "en",
    "arguments" : null,
    "message_text" : { "und" : [
        {
          "value" : "Event Reminder: [message:field-oa-node-ref:title] : @{message:field-oa-date:0:value:short}",
          "format" : "plain_text",
          "safe_value" : "\\u003Cp\\u003EEvent Reminder: [message:field-oa-node-ref:title] : @{message:field-oa-date:0:value:short}\\u003C\\/p\\u003E\\n"
        },
        {
          "value" : "Reminder: [message:field-oa-node-ref:title] : [message:field-oa-date-0:value:short]\\r\\n\\r\\n[message:field-oa-node-ref:body]\\r\\n",
          "format" : "plain_text",
          "safe_value" : "\\u003Cp\\u003EReminder: [message:field-oa-node-ref:title] : [message:field-oa-date-0:value:short]\\u003C\\/p\\u003E\\n\\u003Cp\\u003E[message:field-oa-node-ref:body]\\u003C\\/p\\u003E\\n"
        }
      ]
    }
  }');
  return $items;
}
