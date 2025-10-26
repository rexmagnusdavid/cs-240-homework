/*
 * Homework 8
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw8.h"

#include <assert.h>
#include <malloc_debug.h>
#include <stdio.h>
#include <string.h>

/*
 * Description
 * Checks an effect pattern to see if it is valid.
 *
 * Parameters
 * - effect_pattern: The effect pattern to check
 */

void check_effect_pattern(char *effect_pattern) {
  for (int i = 0; i < strlen(effect_pattern); i++) {
    assert((effect_pattern[i] == '@') ||
           (effect_pattern[i] == '*') ||
           (effect_pattern[i] == '+'));
  }
} /* check_effect_pattern() */

/*
 * Description
 * Returns a pointer to the potion specified
 *
 * Parameters
 * - potions: The head of the linked list of potions
 * - name: The name of the potion
 */

potion_t *get_potion_from_name(potion_t *potions, char *name) {
  for (potion_t *current = potions; current != NULL; current = current->next) {
    if (strcmp(current->name, name) == 0) {
      return current;
    }
  }

  return NULL;
} /* get_potion_from_name() */

/*
 * Description
 * Gets the number of substances in a potion.
 *
 * Parameters
 * - potion: The potion to check
 */

int get_number_of_substances(potion_t *potion) {
  int count = 0;
  for (substance_t *current = potion->substance_list; current != NULL;
      current = current->next) {
    count++;
  }

  return count;
} /* get_number_of_substances() */

/*
 * Description
 * Removes and deallocates a potion.
 *
 * Parameters
 * - previous: The pointer to the previous potion
 * - current: The pointer to the current potion
 */

potion_t *remove_potion(potion_t *previous, potion_t *current) {
  potion_t *next = current->next;
  if (previous != NULL) {
    previous->next = next;
  }

  substance_t *previous_substance = NULL;
  substance_t *current_substance = current->substance_list;
  while (current_substance != NULL) {
    substance_t *next_substance = current_substance->next;
    if (previous_substance != NULL) {
      previous_substance->next = next_substance;
    }

    free(current_substance->name);
    free(current_substance->origin);
    free(current_substance);

    current_substance = next_substance;
  }

  free(current->name);
  free(current->effect_pattern);
  free(current);

  return next;
} /* remove_potion() */

/*
 * Description
 * Allocates and creates a substance_t structure and populates it with the
 * arguments passed in.
 *
 * Parameters
 * - name: The name of the substance
 * - origin: The origin of the substance
 * - potency: The potency of the substance
 */

substance_t *create_substance(char *name, char *origin, double potency) {
  assert(name != NULL);
  assert(origin != NULL);
  assert(potency >= 0.0);

  substance_t *substance = malloc(sizeof(substance_t));
  assert(substance != NULL);

  substance->name = malloc(strlen(name) + 1);
  assert(substance->name != NULL);

  substance->origin = malloc(strlen(origin) + 1);
  assert(substance->origin != NULL);

  strcpy(substance->name, name);
  strcpy(substance->origin, origin);
  substance->potency = potency;
  substance->next = NULL;

  return substance;
} /* create_substance() */

/*
 * Description
 * Allocates and creates a potion_t structure and populates it with the
 * arguments passed in.
 *
 * Parameters
 * - name: The name of the potion
 * - effect_pattern: The effect pattern of the potion.
 */

potion_t *create_potion(char *name, char *effect_pattern) {
  assert(name != NULL);
  assert(effect_pattern != NULL);
  check_effect_pattern(effect_pattern);

  potion_t *potion = malloc(sizeof(potion_t));
  assert(potion != NULL);

  potion->name = malloc(strlen(name) + 1);
  assert(potion->name != NULL);

  potion->effect_pattern = malloc(strlen(effect_pattern) + 1);
  assert(potion->effect_pattern != NULL);

  strcpy(potion->name, name);
  strcpy(potion->effect_pattern, effect_pattern);
  potion->total_potency = 0.0;
  potion->substance_list = NULL;
  potion->next = NULL;

  return potion;
} /* create_potion() */

/*
 * Description
 * Registers a substance into the corresponding potion.
 *
 * Parameters
 * - potions: The head of the linked list of potions
 * - potion_name: The name of the potion to add the substance into
 * - substance: The pointer to the substance struct to add
 */

int add_substance(potion_t *potions, char *potion_name,
                  substance_t *substance) {
  assert(potions != NULL);
  assert(potion_name != NULL);
  assert(substance != NULL);

  potion_t *potion = get_potion_from_name(potions, potion_name);
  if (potion == NULL) {
    return NOT_FOUND;
  }

  for (substance_t *current = potion->substance_list; current != NULL;
      current = current->next) {
    if (strcmp(current->name, substance->name) == 0) {
      return INVALID_MOVE;
    }
  }

  if (potion->substance_list == NULL) {
    potion->substance_list = substance;
    substance->next = NULL;
    potion->total_potency += substance->potency;

    return SUCCESS;
  }

  substance_t *previous = NULL;
  substance_t *current = potion->substance_list;
  while (current != NULL) {
    if ((current->potency >= substance->potency) &&
        (current->next == NULL)) {
      current->next = substance;
      substance->next = NULL;
      potion->total_potency += substance->potency;

      return SUCCESS;
    }

    if (current->potency >= substance->potency) {
      previous = current;
      current = current->next;

      continue;
    }

    if (previous == NULL) {
      potion->substance_list = substance;
      substance->next = current;
      potion->total_potency += substance->potency;

      return SUCCESS;
    }

    previous->next = substance;
    substance->next = current;
    potion->total_potency += substance->potency;

    return SUCCESS;
  }

  return NOT_FOUND;
} /* add_substance() */

/*
 * Description
 * Removes a substance from the corresponding potion.
 *
 * Parameters
 * - potion: The pointer to the potion struct
 * - substance: The pointer to the substance struct to remove
 */

substance_t *remove_substance(potion_t *potion, substance_t *substance) {
  assert(potion != NULL);
  assert(substance != NULL);

  substance_t *previous = NULL;
  substance_t *current = potion->substance_list;
  while (current != NULL) {
    if (current != substance) {
      previous = current;
      current = current->next;

      continue;
    }

    if (previous == NULL) {
      potion->substance_list = current->next;
      current->next = NULL;
      potion->total_potency -= current->potency;

      return substance;
    }

    previous->next = current->next;
    current->next = NULL;
    potion->total_potency -= current->potency;

    return substance;
  }

  return NULL;
} /* remove_substance() */

/*
 * Description
 * Moves a given substance from one potion to another.
 *
 * Parameters
 * - potions: The head of the linked list of potions
 * - from_name: The name of the potion to move the substance from
 * - to_name: The name of the potion to move the substance to
 * - substance: The pointer to the substance struct to move
 */

int move_substances(potion_t *potions, char *from_name, char *to_name,
                    substance_t *substance) {
  assert(potions != NULL);
  assert(from_name != NULL);
  assert(to_name != NULL);
  assert(substance != NULL);

  if (strcmp(from_name, to_name) == 0) {
    return INVALID_MOVE;
  }

  potion_t *from_potion = get_potion_from_name(potions, from_name);
  if (from_potion == NULL) {
    return NOT_FOUND;
  }

  potion_t *to_potion = get_potion_from_name(potions, to_name);
  if (to_potion == NULL) {
    return NOT_FOUND;
  }

  substance_t *remove_result = remove_substance(from_potion, substance);
  if (remove_result == NULL) {
    return NOT_FOUND;
  }

  int add_result = add_substance(potions, to_name, substance);
  if (add_result != SUCCESS) {
    add_substance(potions, from_name, remove_result);

    return add_result;
  };

  return SUCCESS;
} /* move_substances() */

/*
 * Description
 * Goes through all the potions and removes all substances that come from
 * the given origin.
 *
 * Parameters
 * - potions: The head of the linked list of potions
 * - origin: The origin to remove substances from
 */

substance_t *substance_source(potion_t *potions, char *origin) {
  assert(potions != NULL);
  assert(origin != NULL);

  substance_t *substance_list = NULL;
  for (potion_t *potion = potions; potion != NULL; potion = potion->next) {
    substance_t *current_substance = potion->substance_list;
    while (current_substance != NULL) {
      substance_t *next_substance = current_substance->next;
      if (strcmp(current_substance->origin, origin) != 0) {
        current_substance = next_substance;
        continue;
      }

      substance_t *remove_result =
          remove_substance(potion, current_substance);

      if (substance_list == NULL) {
        substance_list = remove_result;
        remove_result->next = NULL;

        current_substance = next_substance;
        continue;
      }

      substance_t *previous = NULL;
      substance_t *current = substance_list;
      while (current != NULL) {
        if ((current->potency >= remove_result->potency) &&
            (current->next == NULL)) {
          current->next = remove_result;
          remove_result->next = NULL;

          break;
        }

        if (current->potency >= remove_result->potency) {
          previous = current;
          current = current->next;

          continue;
        }

        if (previous == NULL) {
          substance_list = remove_result;
          remove_result->next = current;

          break;
        }

        previous->next = remove_result;
        remove_result->next = current;

        break;
      }

      current_substance = next_substance;
      continue;
    }
  }

  return substance_list;
} /* substance_source() */

/*
 * Description
 * Finds the potion with the highest number of substances.
 *
 * Parameters
 * - potions: The head of the linked list of potions
 */

potion_t *highest_substance_potion(potion_t *potions) {
  assert(potions != NULL);

  potion_t *highest = potions;
  int highest_substances = get_number_of_substances(potions);
  for (potion_t *current = potions->next; current != NULL;
      current = current->next) {
    int current_substances = get_number_of_substances(current);
    if (highest_substances > current_substances) {
      continue;
    }

    if (highest_substances == current_substances) {
      if (highest->total_potency <= current->total_potency) {
        continue;
      }
    }

    highest = current;
    highest_substances = current_substances;
  }

  return highest;
} /* highest_substance_potion() */

/*
 * Description
 * Removes and deallocates each substance structure if it has a potency higher
 * than the maximum potency.
 *
 * Parameters
 * - potions: The head of the linked list of potions
 * - effect_pattern: The effect of the potions to remove substances from
 * - max_potency: The highest allowed potency for any susbtance
 */

int remove_potent_substances(potion_t *potions, char *effect_pattern,
                             double max_potency) {
  assert(potions != NULL);
  assert(effect_pattern != NULL);
  assert(max_potency >= 0.0);

  int count = 0;
  for (potion_t *potion = potions; potion != NULL; potion = potion->next) {
    if (strcmp(potion->effect_pattern, effect_pattern) != 0) {
      continue;
    }

    substance_t *current = potion->substance_list;
    while (current != NULL) {
      substance_t *next = current->next;

      if (current->potency <= max_potency) {
        current = next;
        continue;
      }

      substance_t *remove_result = remove_substance(potion, current);
      if (remove_result == NULL) {
        return NOT_FOUND;
      }

      count++;
      free(remove_result->name);
      free(remove_result->origin);
      free(remove_result);
      current = next;
    }
  }

  if (count == 0) {
    return NOT_FOUND;
  }

  return SUCCESS;
} /* remove_potent_substances() */

/*
 * Description
 * Removes and deallocates certain types of potions and all of their
 * associated data.
 *
 * Parameters
 * - potions: The pointer to a pointer of the head of the linked list of potions
 * - effect_pattern: The effect of potions to remove
 */

int purify_potions(potion_t **potions, char effect) {
  assert(potions != NULL);
  assert(*potions != NULL);
  assert((effect == '@') ||
         (effect == '*') ||
         (effect == '+'));

  int count = 0;

  potion_t *previous = NULL;
  potion_t *current = *potions;
  while (current != NULL) {
    int resistance_count = 0;
    int damage_count = 0;
    int recovery_count = 0;

    for (int i = 0; i < strlen(current->effect_pattern); i++) {
      if (current->effect_pattern[i] == '@') {
        resistance_count++;
      }

      if (current->effect_pattern[i] == '*') {
        damage_count++;
      }

      if (current->effect_pattern[i] == '+') {
        recovery_count++;
      }
    }

    char dominant = '+';
    if ((resistance_count > damage_count) &&
        (resistance_count > recovery_count)) {
      dominant = '@';
    }

    if ((damage_count > recovery_count) &&
        (damage_count > resistance_count)) {
      dominant = '*';
    }

    if (dominant != effect) {
      previous = current;
      current = current->next;

      continue;
    }

    current = remove_potion(previous, current);

    if (previous == NULL) {
      *potions = current;
    }

    count++;
  }

  if (count == 0) {
    return NOT_FOUND;
  }

  return count;
} /* purify_potions() */

/*
 * Description
 * Removes any potion that has a substance from a cursed origin.
 *
 * Parameters
 * - potions: The pointer to a pointer of the head of the linked list of potions
 * - cursed_origin: The origin of cursed potions
 */

int cursed_potions(potion_t **potions, char *cursed_origin) {
  assert(potions != NULL);
  assert(*potions != NULL);
  assert(cursed_origin != NULL);

  int count = 0;

  potion_t *previous = NULL;
  potion_t *current = *potions;
  while (current != NULL) {
    substance_t *cursed_substance = NULL;
    for (substance_t *current_substance = current->substance_list;
        current_substance != NULL;
        current_substance = current_substance->next) {
      if (strcmp(current_substance->origin, cursed_origin) == 0) {
        cursed_substance = current_substance;
      }
    }

    if (cursed_substance == NULL) {
      previous = current;
      current = current->next;

      continue;
    }

    current = remove_potion(previous, current);

    if (previous == NULL) {
      *potions = current;
    }

    count++;
  }

  if (count == 0) {
    return NOT_FOUND;
  }

  return count;
} /* cursed_potions() */
