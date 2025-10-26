/*
 * Homework 1
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

/* Include provided header file which contains declarations for functions and
 * global variables */

#include "hw1.h"
#include <stdio.h>

/* Write your code here */

#define ASCII_BEFORE_UPPERCASE (64)
#define ASCII_AFTER_UPPERCASE (91)
#define NUM_OF_LETTERS (26)

char g_secret_msg[MAX_MESSAGE_LEN] = {};
char g_encoded_msg[MAX_MESSAGE_LEN] = {};
char g_cipher_key[MAX_MESSAGE_LEN] = {};

/*
 * This functon returns the Euclidean modulo of two integers
 */

int modulo(int a, int b) {
  return (a + b) % b;
} /* modulo() */

/*
 * This function will encode a given secret message using a given key
 */

int encode_message(int length) {
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    return ERROR;
  }

  for (int i = 0; i < length; i++) {
    if ((g_secret_msg[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_secret_msg[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    if ((g_cipher_key[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_cipher_key[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    int secret_char = g_secret_msg[i] - ASCII_BEFORE_UPPERCASE - 1;
    int cipher_char = g_cipher_key[i] - ASCII_BEFORE_UPPERCASE;
    int encoded_char = modulo(secret_char + cipher_char, NUM_OF_LETTERS) +
	      ASCII_BEFORE_UPPERCASE + 1;

    g_encoded_msg[i] = encoded_char;
  }

  return OK;
} /* encode_message() */

/*
 * This function will decode a given encoded message using a given key
 */

int decode_message(int length) {
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    return ERROR;
  }

  for (int i = 0; i < length; i++) {
    if ((g_encoded_msg[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_encoded_msg[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    if ((g_cipher_key[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_cipher_key[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    int encoded_char = g_encoded_msg[i] - ASCII_BEFORE_UPPERCASE - 1;
    int cipher_char = g_cipher_key[i] - ASCII_BEFORE_UPPERCASE;
    int secret_char = modulo(encoded_char - cipher_char, NUM_OF_LETTERS) +
	      ASCII_BEFORE_UPPERCASE + 1;

    g_secret_msg[i] = secret_char;
  }

  return OK;
} /* decode_message() */

/*
 * This function will calculate the key used to produce a given code
 */

int calculate_key(int length) {
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    return ERROR;
  }

  for (int i = 0; i < length; i++) {
    if ((g_secret_msg[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_secret_msg[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    if ((g_encoded_msg[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_encoded_msg[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    int secret_char = g_secret_msg[i] - ASCII_BEFORE_UPPERCASE - 1;
    int encoded_char = g_encoded_msg[i] - ASCII_BEFORE_UPPERCASE - 1;
    int cipher_char = modulo(encoded_char - secret_char - 1, NUM_OF_LETTERS) +
	      ASCII_BEFORE_UPPERCASE + 1;

    g_cipher_key[i] = cipher_char;
  }

  return OK;
} /* calculate_key() */

/*
 * This function will verify whether an given message is encoded correctly
 */

int verify_encoding(int length) {
  if ((length <= 0) || (length > MAX_MESSAGE_LEN)) {
    return ERROR;
  }

  int mismatched_index = -1;

  for (int i = 0; i < length; i++) {
    if ((g_secret_msg[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_secret_msg[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    if ((g_cipher_key[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_cipher_key[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    if ((g_encoded_msg[i] <= ASCII_BEFORE_UPPERCASE) ||
	      (g_encoded_msg[i] >= ASCII_AFTER_UPPERCASE)) {
      return ERROR;
    }

    int secret_char = g_secret_msg[i] - ASCII_BEFORE_UPPERCASE - 1;
    int cipher_char = g_cipher_key[i] - ASCII_BEFORE_UPPERCASE;
    int encoded_char = modulo(secret_char + cipher_char, NUM_OF_LETTERS) +
	      ASCII_BEFORE_UPPERCASE + 1;

    if ((encoded_char != g_encoded_msg[i]) && (mismatched_index == -1)) {
      mismatched_index = i;
    }
  }

  if (mismatched_index != -1) {
    return mismatched_index;
  }

  return OK;
} /* verify_encoding() */
