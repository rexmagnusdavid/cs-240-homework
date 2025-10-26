/*
 * Homework 7
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw7.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

#define LEN_OF_ALPHABET (26)
#define MAX_ASCII (128)
#define SUSPICIOUS_REPETITION (5)
#define A_ASCII ('a')
#define NUL_CHAR ('\0')
#define VERTICAL_BAR_CHAR ('|')

int g_user_count = 0;
user_t g_user_array[MAX_USERS] = {};
user_t *g_relays[MAX_RELAYS] = {};

/* Description
 * Shifts a letter in the alphabet, looping back if exiting range of a-z.
 *
 * Parameters
 * - letter: The original letter
 * - shift: The amount to shift by
 */

char shift_letter(char letter, int shift) {
  letter -= A_ASCII;
  letter += shift;
  letter = ((letter % LEN_OF_ALPHABET) + LEN_OF_ALPHABET) % LEN_OF_ALPHABET;
  letter += A_ASCII;
  return letter;
} /* shift_letter() */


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
      g_user_array[g_user_count].contact_ptrs[contact_count] = NULL;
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
      g_user_array[g_user_count].contact_ptrs[i] = NULL;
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
 * Links users together by populating the contact_ptrs array of each user,
 * returning SUCCESS or an appropriate error code.
 */

int connect_users() {
  if (g_user_count == 0) {
    return NO_DATA;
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

      g_user_array[i].contact_ptrs[j] = &g_user_array[contact_index];
    }
  }

  return SUCCESS;
} /* connect_users() */

/* Description
 * Sets up the global g_relays array to simulate a relay path between the
 * sender and the receiver.
 *
 * Parameters
 * - sender: A pointer to the sender
 * - receiver: A pointer to the receiver
 */

int populate_relays(user_t *sender, user_t *receiver) {
  assert(sender != NULL);
  assert(receiver != NULL);
  assert(sender != receiver);

  if (g_user_count == 0) {
    return NO_DATA;
  }

  int sender_index = find_username(sender->username);
  if (sender_index < 0) {
    return sender_index;
  }

  int receiver_index = find_username(receiver->username);
  if (receiver_index < 0) {
    return receiver_index;
  }

  for (int i = 0; i < MAX_RELAYS; i++) {
    g_relays[i] = NULL;
  }

  g_relays[0] = sender;
  for (int i = 1; i < MAX_RELAYS; i++) {
    int highest_network_speed = 0;
    char highest_username[MAX_NAME_SIZE] = {};
    struct user *highest_pointer = g_relays[i - 1];
    for (int j = 0; j < MAX_CONTACTS; j++) {
      if (g_relays[i - 1]->network_speeds[j] == 0) {
        break;
      }

      int contact_index = find_username(g_relays[i - 1]->contacts[j]);
      if (contact_index < 0) {
        return contact_index;
      }

      if (highest_network_speed > g_relays[i - 1]->network_speeds[j]) {
        continue;
      }

      if ((highest_network_speed == g_relays[i - 1]->network_speeds[j]) &&
          (strcmp(highest_username, g_relays[i - 1]->username) < 0)) {
        continue;
      }

      highest_network_speed = g_relays[i - 1]->network_speeds[j];
      strcpy(highest_username, g_relays[i - 1]->username);
      highest_pointer = g_relays[i - 1]->contact_ptrs[j];
    }

    g_relays[i] = highest_pointer;

    if (strcmp(highest_pointer->username, receiver->username) == 0) {
      return (i + 1);
    }
  }

  return NO_RELAYS;
} /* populate_relays() */

/* Description
 * Encrypts a message through the global relays array using a Caesar cipher.
 *
 * Parameters
 * - message: A pointer to the string containing the message
 * - encrypted_message: A pointer to the string containing the encrypted
 *   message
 */

int encrypt_message_through_relays(char *message, char *encrypted_message) {
  assert(message != NULL);
  assert(encrypted_message != NULL);

  if (g_relays[0] == NULL) {
    return NO_RELAYS;
  }

  if (strlen(message) > MAX_MESSAGE_SIZE) {
    return INVALID_MESSAGE;
  }

  for (int i = 0; i < MAX_RELAYS; i++) {
    if (g_relays[i] == NULL) {
      continue;
    }

    int shift = strlen(g_relays[i]->encryption_key);
    for (int j = 0; j < strlen(message); j++) {
      message[j] = shift_letter(message[j], shift);
    }
  }

  strcpy(encrypted_message, message);

  return SUCCESS;
} /* encrypt_message_through_relays() */

/* Description
 * Decrypts a message recieved through the global relays array by reversing
 * the Caesar cipher applied at each relay.
 *
 * Parameters
 * - encrypted_message: A pointer to the string containing the encrypted
 *   message
 * - decrypted_message: A pointer to the string containing the decrypted
 *   message
 */

int decrypt_message_through_relays(char *encrypted_message,
                                   char *decrypted_message) {
  assert(encrypted_message != NULL);
  assert(decrypted_message != NULL);

  if (g_relays[0] == NULL) {
    return NO_RELAYS;
  }

  if (strlen(encrypted_message) > MAX_MESSAGE_SIZE) {
    return INVALID_MESSAGE;
  }

  for (int i = MAX_RELAYS - 1; i >= 0; i--) {
    if (g_relays[i] == NULL) {
      continue;
    }

    int shift = strlen(g_relays[i]->encryption_key);
    for (int j = 0; j < strlen(encrypted_message); j++) {
      encrypted_message[j] = shift_letter(encrypted_message[j], -shift);
    }
  }

  strcpy(decrypted_message, encrypted_message);

  return SUCCESS;
} /* decrypt_message_through_relays() */

/* Description
 * Identifies suspicious relays in a user's contacts based on the frequency of
 * the character q in their encrpytion keys.
 *
 * Parameters
 * - user: The user to check
 */

int find_suspicious_relays(user_t *user) {
  assert(user != NULL);

  if (g_user_count == 0) {
    return NO_DATA;
  }

  int index = find_username(user->username);
  if (index < 0) {
    return index;
  }

  int suspicious_relays = 0;
  for (int i = 0; i < MAX_CONTACTS; i++) {
    if (user->network_speeds[i] == 0) {
      break;
    }

    int table[MAX_ASCII] = {};
    for (int j = 0; j < MAX_KEY_SIZE; j++) {
      char query = user->contact_ptrs[i]->encryption_key[j];
      if (query == NUL_CHAR) {
        continue;
      }

      table[(int) query]++;
      if (table[(int) query] > SUSPICIOUS_REPETITION) {
        suspicious_relays++;
        break;
      }
    }
  }

  return suspicious_relays;
} /* find_suspicious_relays() */
