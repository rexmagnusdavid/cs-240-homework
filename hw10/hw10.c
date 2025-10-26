/*
 * Homework 10
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw10.h"

#include <assert.h>
#include <malloc_debug.h>
#include <stdio.h>
#include <string.h>

/*
 * Description
 * Dynamically allocates memory for a new person and populates it with the
 * given arguments.
 *
 * Parameters
 * - name: The name of the person
 * - birth_year: The birth year of the person
 * - father: The father of the person
 * - mother: The mother of the person
 */

person_t *create_person(char *name, int birth_year, person_t *father,
                        person_t *mother) {
  assert(name != NULL);
  assert(birth_year >= 0);

  person_t *person = malloc(sizeof(person_t));
  assert(person != NULL);

  person->name = malloc(strlen(name) + 1);
  assert(person->name != NULL);

  strcpy(person->name, name);
  person->birth_year = birth_year;
  person->father = father;
  person->mother = mother;
  person->first_child = NULL;
  person->next_sibling = NULL;

  person_t *parent = person->mother;
  if (person->father != NULL) {
    parent = person->father;
  }

  if (parent == NULL) {
    return person;
  }

  person_t *head = parent->first_child;
  if (head == NULL) {
    if (person->mother != NULL) {
      person->mother->first_child = person;
    }

    if (person->father != NULL) {
      person->father->first_child = person;
    }

    return person;
  }

  person_t *previous = NULL;
  person_t *current = head;
  while ((current != NULL) && (current->birth_year < person->birth_year)) {
    previous = current;
    current = current->next_sibling;
  }

  person->next_sibling = current;

  if (previous == NULL) {
    if (person->mother != NULL) {
      person->mother->first_child = person;
    }

    if (person->father != NULL) {
      person->father->first_child = person;
    }

    return person;
  }

  previous->next_sibling = person;

  return person;
} /* create_person() */

/*
 * Description
 * Returns the corresponding parrent of the person.
 *
 * Parameters
 * - person: The person
 * - parent: The parent to return
 */

person_t *get_parent(person_t *person, enum parent parent) {
  assert(person != NULL);
  assert((parent == MOTHER) || (parent == FATHER));

  if (parent == MOTHER) {
    return person->mother;
  }

  return person->father;
} /* get_parent() */

/*
 * Description
 * Checks if a person is an ancestor of another person.
 *
 * Parameters
 * - ancestor: The ancestor
 * - person: The person
 */

int check_ancestor(person_t *ancestor, person_t *person) {
  if (person == NULL) {
    return 0;
  }

  if (person->mother == ancestor) {
    return 1;
  }

  if (person->father == ancestor) {
    return 1;
  }

  return check_ancestor(ancestor, person->mother) ||
      check_ancestor(ancestor, person->father);
} /* check_ancestor() */

/*
 * Description
 * Finds and returns the closest common ancestor of two given individuals
 * in the family tree.
 *
 * Parameters
 * - person1: The first person
 * - person2: The second person
 */

person_t *get_common_ancestor(person_t *person1, person_t *person2) {
  assert(person1 != NULL);
  assert(person2 != NULL);

  if (check_ancestor(person1, person2) == 1) {
    return person1;
  }

  if (check_ancestor(person1, person2) == 1) {
    return person2;
  }

  person_t *ancestor = NULL;

  if (person1->mother != NULL) {
    ancestor = get_common_ancestor(person1->mother, person2);
  }

  if (ancestor != NULL) {
    return ancestor;
  }

  if (person1->father != NULL) {
    ancestor = get_common_ancestor(person1->father, person2);
  }

  return ancestor;
} /* get_common_ancestor() */

/*
 * Description
 * The same as print_ancestory, but keeps track of the current depth. This
 * feels like "cheesing" the problem, but it is what it is.
 *
 * Parameters
 * - person: The person
 * - depth: The depth to print
 * - current: The current depth
 */

void print_ancestry_recursively(person_t *person, int depth, int current) {
  if (person == NULL) {
    return;
  }

  if ((current > depth) && (depth != -1)) {
    return;
  }

  for (int i = 1; i < current; i++) {
    printf("|  ");
  }

  if (current > 0) {
    printf("|- ");
  }

  printf("%s\n", person->name);

  if (person->mother != NULL) {
    print_ancestry_recursively(person->mother, depth, current + 1);
  }

  if (person->father != NULL) {
    print_ancestry_recursively(person->father, depth, current + 1);
  }

  return;
} /* print_ancestry_recursively() */

/*
 * Description
 * Recursively prints a person's ancestory up to a given depth limit.
 *
 * Parameters
 * - person: The person
 * - depth: The depth to print
 */

void print_ancestry(person_t *person, int depth) {
  assert(person != NULL);
  assert(depth >= -1);

  print_ancestry_recursively(person, depth, 0);

  return;
} /* print_ancestry() */

/*
 * Description
 * The same as print_descendants, but keeps track of the current depth. This
 * feels like "cheesing" the problem, but it is what it is.
 *
 * Parameters
 * - person: The person
 * - depth: The depth to print
 * - current: The current depth
 */

void print_descedants_recursively(person_t *person, int depth, int current) {
  if (person == NULL) {
    return;
  }

  if ((current > depth) && (depth != -1)) {
    return;
  }

  for (int i = 1; i < current; i++) {
    printf("|  ");
  }

  if (current > 0) {
    printf("|- ");
  }

  printf("%s\n", person->name);

  for (person_t *child = person->first_child; child != NULL;
      child = child->next_sibling) {
    print_descedants_recursively(child, depth, current + 1);
  }

  return;
} /* print_descedants_recursively() */

/*
 * Description
 * Recursively prints a person's descendants down to a given depth limit.
 *
 * Parameters
 * - person: The person
 * - depth: The depth to print
 */

void print_descendants(person_t *person, int depth) {
  assert(person != NULL);
  assert(depth >= -1);

  print_descedants_recursively(person, depth, 0);

  return;
} /* print_descendants() */

/*
 * Description
 * Compares two people to see who is older.
 *
 * Parameters
 * - person1: The first person
 * - person2: The second person
 */

person_t *compare_older(person_t *person1, person_t *person2) {
  if (person1 == NULL) {
    return person2;
  }

  if (person2 == NULL) {
    return person1;
  }

  if (person1->birth_year < person2->birth_year) {
    return person1;
  }

  if (person1->birth_year > person2->birth_year) {
    return person2;
  }

  if (strcmp(person1->name, person2->name) < 0) {
    return person1;
  }

  return person2;
} /* compare_older() */

/*
 * Description
 * Traverses a person's tree looking for the oldest known ancestor in it.
 *
 * Parameters
 * - person: The person
 */

person_t *find_oldest_ancestor(person_t *person) {
  assert(person != NULL);

  person_t *oldest_ancestor = NULL;

  if (person->mother != NULL) {
    oldest_ancestor = compare_older(oldest_ancestor,
        compare_older(person->mother,
        find_oldest_ancestor(person->mother)));
  }

  if (person->father != NULL) {
    oldest_ancestor = compare_older(oldest_ancestor,
        compare_older(person->father,
        find_oldest_ancestor(person->father)));
  }

  return oldest_ancestor;
} /* find_oldest_ancestor() */

/*
 * Description
 * Sorts cousins based on birth year and/or name using insertion sort, thanks
 * to some psuedocode from CS 18200.
 *
 * Parameters
 * - cousins: The array of cousins.
 * - num_of_cousins: The number of cousins.
 */

void sort_cousins(person_t **cousins, int num_of_cousins) {
  for (int i = 1; i < num_of_cousins; i++) {
    person_t *key = cousins[i];

    int j = i - 1;
    while (j >= 0) {
      int comparison = 0;

      if (cousins[j]->birth_year != key->birth_year) {
        comparison = cousins[j]->birth_year - key->birth_year;
      }
      else {
        comparison = strcmp(cousins[j]->name, key->name);
      }

      if (comparison > 0) {
        cousins[j + 1] = cousins[j];
        j--;
      }
      else {
        break;
      }
    }

    cousins[j + 1] = key;
  }

  return;
} /* sort_cousins() */

/*
 * Description
 * Returns a dynamically allocated array of pointers to all of the person's
 * cousins.
 *
 * Parameters
 * - person: The person
 * - num_of_cousins: The number of cousins
 */

person_t **get_cousins(person_t *person, int *num_of_cousins) {
  assert(person != NULL);
  assert(num_of_cousins != NULL);

  *num_of_cousins = 0;

  if (person->mother != NULL) {
    for (person_t *sibling = person->mother->next_sibling; sibling != NULL;
        sibling = sibling->next_sibling) {
      for (person_t *child = sibling->first_child; child != NULL;
          child = child->next_sibling) {
        (*num_of_cousins)++;
      }
    }
  }

  if (person->father != NULL) {
    for (person_t *sibling = person->father->next_sibling; sibling != NULL;
        sibling = sibling->next_sibling) {
      for (person_t *child = sibling->first_child; child != NULL;
          child = child->next_sibling) {
        (*num_of_cousins)++;
      }
    }
  }

  if (*num_of_cousins == 0) {
    return NULL;
  }

  person_t **cousins = malloc(sizeof(person_t *) * *num_of_cousins);
  assert(cousins != NULL);

  int index = 0;
  if (person->mother != NULL) {
    for (person_t *sibling = person->mother->next_sibling; sibling != NULL;
        sibling = sibling->next_sibling) {
      for (person_t *child = sibling->first_child; child != NULL;
          child = child->next_sibling) {
        cousins[index++] = child;
      }
    }
  }

  if (person->father != NULL) {
    for (person_t *sibling = person->father->next_sibling; sibling != NULL;
        sibling = sibling->next_sibling) {
      for (person_t *child = sibling->first_child; child != NULL;
          child = child->next_sibling) {
        cousins[index++] = child;
      }
    }
  }

  sort_cousins(cousins, *num_of_cousins);

  return cousins;
} /* get_cousins() */

/*
 * Description
 * Deletes the entire tree given by the root and all associated data
 * recursively.
 *
 * Parameters
 * - root: The root of the tree
 */

void delete_tree(person_t **root) {
  assert(root != NULL);
  assert(*root != NULL);

  if ((*root)->mother != NULL) {
    delete_tree(&((*root)->mother));
  }

  if ((*root)->father != NULL) {
    delete_tree(&((*root)->father));
  }

  person_t *first_child = *root;
  person_t *parent = (*root)->mother;
  if ((*root)->father != NULL) {
    parent = (*root)->father;
  }

  if (parent != NULL) {
    first_child = parent->first_child;
  }

  person_t *current = first_child;
  while (current != NULL) {
    person_t *next = current->next_sibling;

    for (person_t *child = current->first_child; child != NULL;
        child = child->next_sibling) {
      if (child->mother == current) {
        child->mother = NULL;
      }

      if (child->father == current) {
        child->father = NULL;
      }
    }

    free(current->name);
    free(current);

    current = next;
  }

  *root = NULL;
  root = NULL;

  return;
} /* delete_tree() */
