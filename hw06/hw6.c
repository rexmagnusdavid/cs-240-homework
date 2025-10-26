/*
 * Homework 6
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw6.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

#define ASCII_MAX (128)
#define VERTICAL_BAR_CHAR ('|')
#define NUL_CHAR ('\0')
#define OVERLOADED_CONNECTION_COUNT (2)
#define STRONG_ENCRYPTION_KEY_LENGTH (8)
#define WEAK_ENCRYPTION_KEY_REPEATED (4)
#define STRONG_ENCRYPTION_KEY (1)
#define WEAK_ENCRYPTION_KEY (0)

int g_user_count = 0;
user_t g_user_array[MAX_USERS] = {};

/* Description
 * Finds the index that a username appears in g_user_array. Errors if
 * the username is a duplicate.
 *
 * Parameters
 * - username: The username to check
 */

int find_username(char *username) {
  int line = 0;
  int count = 0;
  for (int i = 0; i < g_user_count; i++) {
    if (strcmp(g_user_array[i].username, username) == 0) {
      line = i;
      count++;
    }
  }

  if (count > 1) {
    return DUPLICATE_NAMES;
  }

  if (count < 1) {
    return NOT_FOUND;
  }

  return line;
} /* find_username() */

/* Description
 * Reads the list of users from the file whose name is given by in_file
 * and stores it in g_user_count and g_user_array.
 *
 * Parameters
 * - in_file: The input file to read from
 */

int read_users(char *in_file) {
  assert(in_file != NULL);
  FILE *file = fopen(in_file, "r");
  if (file == NULL) {
    return FILE_READ_ERR;
  }
  g_user_count = 0;
  while (1) {
    if (g_user_count >= MAX_USERS) {
      fclose(file);
      file = NULL;
      return TOO_MUCH_DATA;
    }
    char username_buffer[MAX_BUF_SIZE] = {};
    char encryption_key_buffer[MAX_BUF_SIZE] = {};
    int line_items = fscanf(file, "%99[^$]$%99[^$]$",
        username_buffer, encryption_key_buffer);
    if (line_items == EOF) {
      break;
    }
    if (line_items != 2) {
      fclose(file);
      file = NULL;
      return BAD_RECORD;
    }
    if (strlen(username_buffer) >= MAX_NAME_SIZE) {
      fclose(file);
      file = NULL;
      return BAD_RECORD;
    }
    strncpy(g_user_array[g_user_count].username, username_buffer,
        MAX_NAME_SIZE);
    strncpy(g_user_array[g_user_count].encryption_key, encryption_key_buffer,
        MAX_KEY_SIZE);
    g_user_array[g_user_count].encryption_key[MAX_KEY_SIZE - 1] = NUL_CHAR;
    int contact_count = 0;
    while (1) {
      if (fgetc(file) != VERTICAL_BAR_CHAR) {
        break;
      }
      if (contact_count >= MAX_CONTACTS) {
        fclose(file);
        file = NULL;
        return BAD_RECORD;
      }
      char contact_username_buffer[MAX_BUF_SIZE] = {};
      int contact_items = fscanf(file, "%99[^+]+%d",
          contact_username_buffer,
          &g_user_array[g_user_count].network_speeds[contact_count]);
      if (contact_items != 2) {
        fclose(file);
        file = NULL;
        return BAD_RECORD;
      }
      if (strlen(contact_username_buffer) >= MAX_NAME_SIZE) {
        fclose(file);
        file = NULL;
        return BAD_RECORD;
      }
      strncpy(g_user_array[g_user_count].contacts[contact_count],
          contact_username_buffer, MAX_NAME_SIZE);
      if (g_user_array[g_user_count].network_speeds[contact_count] <= 0) {
        fclose(file);
        file = NULL;
        return BAD_RECORD;
      }
      contact_count++;
    }
    for (int i = contact_count; i < MAX_CONTACTS; i++) {
      strncpy(g_user_array[g_user_count].contacts[i], "",
          MAX_NAME_SIZE);
      g_user_array[g_user_count].network_speeds[i] = 0;
    }
    g_user_count++;
  }

  fclose(file);
  file = NULL;
  if (g_user_count <= 0) {
    return NO_DATA;
  }
  for (int i = 0; i < g_user_count; i++) {
    int index = find_username(g_user_array[i].username);
    if (index < 0) {
      return index;
    }
  }
  for (int i = 0; i < g_user_count; i++) {
    for (int j = 0; j < MAX_CONTACTS; j++) {
      if (g_user_array[i].network_speeds[j] == 0) {
        break;
      }
      int contact_index = find_username(g_user_array[i].contacts[j]);
      if (contact_index < 0) {
        return contact_index;
      }
    }
  }
  return g_user_count;
} /* read_users() */

/* Description
 * This function will find “overloaded nodes” in g_user_array.
 * A node is considered overloaded if both of the following conditions are met:
 * 1. The node has at least 2 outgoing connections and at least 2 incoming
 *    connections.
 * 2. The average network speed for outgoing connections is less than half the
 *    average network speed for incoming connections.
 */

int find_overloaded_nodes(void) {
  if (g_user_count <= 0) {
    return NO_DATA;
  }

  int inbound_network_speed[MAX_USERS] = {};
  int inbound_connections[MAX_USERS] = {};
  int outbound_network_speed[MAX_USERS] = {};
  int outbound_connections[MAX_USERS] = {};

  int overloaded_count = 0;
  for (int i = 0; i < g_user_count; i++) {
    int outbound_index = find_username(g_user_array[i].username);
    if (outbound_index < 0) {
      return outbound_index;
    }
  }

  for (int outbound_index = 0; outbound_index < g_user_count;
      outbound_index++) {
    for (int j = 0; j < MAX_CONTACTS; j++) {
      if (g_user_array[outbound_index].network_speeds[j] == 0) {
        break;
      }

      int inbound_index =
          find_username(g_user_array[outbound_index].contacts[j]);
      if (inbound_index < 0) {
        return inbound_index;
      }

      inbound_network_speed[inbound_index] +=
          g_user_array[outbound_index].network_speeds[j];
      inbound_connections[inbound_index]++;
      outbound_network_speed[outbound_index] +=
          g_user_array[outbound_index].network_speeds[j];
      outbound_connections[outbound_index]++;
    }
  }

  for (int i = 0; i < g_user_count; i++) {
    if (inbound_connections[i] < OVERLOADED_CONNECTION_COUNT) {
      continue;
    }

    if (outbound_connections[i] < OVERLOADED_CONNECTION_COUNT) {
      continue;
    }

    int half_of_average_inbound_network_speed =
        (inbound_network_speed[i] / inbound_connections[i]) / 2;
    int average_outbound_network_speed =
        outbound_network_speed[i] / outbound_connections[i];

    if (average_outbound_network_speed >=
        half_of_average_inbound_network_speed) {
      continue;
    }

    overloaded_count++;
  }

  return overloaded_count;
} /* find_overloaded_nodes() */

/* Description
 * This function evaluates the strength of a user’s encryption key based on
 * the frequency of characters. Specifically, if the encryption key contains
 * a character that appears more than 4 times or if the encryption key is
 * shorter than 8 characters, the key is considered weak.
 *
 * Parameters
 * - username: The username of the user to evaluate
 */

int encryption_key_strength(char *username) {
  assert(username != NULL);

  if (g_user_count <= 0) {
    return NO_DATA;
  }

  int index = find_username(username);
  if (index < 0) {
    return index;
  }

  int encryption_key_length = strlen(g_user_array[index].encryption_key);
  if (encryption_key_length < STRONG_ENCRYPTION_KEY_LENGTH) {
    return STRONG_ENCRYPTION_KEY;
  }

  int ascii_count[ASCII_MAX] = {};
  for (int i = 0; i < encryption_key_length; i++) {
    ascii_count[(int) g_user_array[index].encryption_key[i]]++;
    if (ascii_count[(int) g_user_array[index].encryption_key[i]] >
        WEAK_ENCRYPTION_KEY_REPEATED) {
      return STRONG_ENCRYPTION_KEY;
    }
  }

  return WEAK_ENCRYPTION_KEY;
} /* encryption_key_strength() */
