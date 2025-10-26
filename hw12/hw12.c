/*
 * Homework 12
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw12.h"

#include <assert.h>
#include <malloc_debug.h>
#include <stdio.h>
#include <string.h>

/*
 * Function to print the internal data of a spellbook_t struct passed as a void
 * pointer to standard out.
 */

void print_spellbook(void *p) {
  spellbook_t *ptr = (spellbook_t *) p;
  assert(ptr && ptr->title);
  printf("Title: %s\nSpell Count: %d\nArcane Density: %.2f\n"
         "Year Written: %04d\n",
         ptr->title, ptr->spell_count, ptr->arcane_density, ptr->year_written);

  return;
} /* print_spellbook() */

/*
 * Function to print the internal data of an ai_core_t struct passed as a void
 * pointer to standard out.
 */

void print_ai_core(void *p) {
  ai_core_t *ptr = (ai_core_t *) p;
  assert(ptr && ptr->model_id);
  printf("Model ID: %s\nProcessor Speed: %.2f\nNumber of Algorithms: %d\n"
         "Firmware Version: %d\n",
         ptr->model_id, ptr->processor_speed, ptr->num_algorithms,
         ptr->firmware_version);

  return;
} /* print_ai_core() */

/*
 * Function to print a tree node by dynamically dispatching the print function
 * stored in the node on the data stored in the node.
 */

void print_node(node_t *n_ptr) {
  assert(n_ptr && n_ptr->data && n_ptr->print);
  (n_ptr->print)(n_ptr->data);

  return;
} /* print_node() */

/*
 * Function to recursively print the tree using an in-order traversal.
 */

void print_tree(node_t *root) {
  if (!root) {
    return;
  }
  print_tree(root->left_child);
  print_node(root);
  print_tree(root->right_child);

  return;
} /* print_tree() */

/*
 * Function to dynamically allocate and initialize a new node_t structure.
 */

void create_node(node_t **n_ptr, void *data, void (*print)(void *),
                 void (*delete)(void **), int (*compare)(void *, void *)) {
  assert(n_ptr != NULL);
  assert(*n_ptr == NULL);
  assert(data != NULL);
  assert(print != NULL);
  assert(delete != NULL);
  assert(compare != NULL);

  *n_ptr = malloc(sizeof(node_t));
  assert(*n_ptr != NULL);

  (*n_ptr)->left_child = NULL;
  (*n_ptr)->right_child = NULL;
  (*n_ptr)->data = data;
  (*n_ptr)->print = print;
  (*n_ptr)->delete = delete;
  (*n_ptr)->compare = compare;

  return;
} /* create_node() */

/*
 * Function to use the delete callback to free the dynamically allocated data,
 * freeing the node and setting the pointer to NULL.
 */

void delete_node(node_t **n_ptr) {
  assert(n_ptr != NULL);
  assert(*n_ptr != NULL);
  assert((*n_ptr)->left_child == NULL);
  assert((*n_ptr)->right_child == NULL);

  (*n_ptr)->delete(&(*n_ptr)->data);

  free(*n_ptr);
  *n_ptr = NULL;

  return;
} /* delete_node() */

/*
 * Function to recursively insert the given node into the tree based on the
 * compare function provided in the existing tree.
 */

void insert_node(node_t **root, node_t *n_ptr) {
  assert(root != NULL);
  assert(n_ptr != NULL);

  if (*root == NULL) {
    *root = n_ptr;
    return;
  }

  int comparison = (*root)->compare((*root)->data, n_ptr->data);
  if (comparison >= 0) {
    insert_node(&(*root)->left_child, n_ptr);
  }

  if (comparison < 0) {
    insert_node(&(*root)->right_child, n_ptr);
  }

  return;
} /* insert_node() */

/*
 * Function to count the number of matching nodes in a tree.
 */

int count_matching_nodes(node_t *root, void *target) {
  if (root == NULL) {
    return 0;
  }

  int count = 0;
  if (root->compare(root->data, target) == 0) {
    count++;
  }

  count += count_matching_nodes(root->left_child, target);
  count += count_matching_nodes(root->right_child, target);

  return count;
} /* count_matching_nodes() */

/*
 * Function to add matching nodes in a tree to an array.
 */

void add_matching_nodes(node_t *root, void *target, node_t **arr, int *index) {
  if (root == NULL) {
    return;
  }

  if (root->compare(root->data, target) == 0) {
    arr[*index] = root;
    (*index)++;
  }

  add_matching_nodes(root->left_child, target, arr, index);
  add_matching_nodes(root->right_child, target, arr, index);

  return;
} /* add_matching_nodes() */

/*
 * Function to search the tree using a prefix traversal to find all nodes whose
 * data matches the given target (according to the compare function).
 */

node_t **find_nodes(node_t *root, void *target, int *count) {
  assert(root != NULL);
  assert(target != NULL);
  assert(count != NULL);

  *count = count_matching_nodes(root, target);

  if (*count == 0) {
    return NULL;
  }

  node_t **arr = malloc(*count * sizeof(node_t *));
  assert(arr != NULL);

  int index = 0;
  add_matching_nodes(root, target, arr, &index);

  return arr;
} /* find_nodes() */

/*
 * Function to recursively free all nodes in the tree. Use the delete function
 * of each node to free the internal data. Then free the node itself.
 */

void delete_tree(node_t **root) {
  assert(root != NULL);

  if (*root == NULL) {
    return;
  }

  if ((*root)->left_child != NULL) {
    delete_tree(&(*root)->left_child);
  }

  if ((*root)->right_child != NULL) {
    delete_tree(&(*root)->right_child);
  }

  delete_node(root);

  return;
} /* delete_tree() */

/*
 * Function to remove the specified node from the tree rooted at the first
 * argument.
 */

void remove_node(node_t **root, node_t *n_ptr) {
  assert(root != NULL);
  assert(n_ptr != NULL);

  node_t **current = root;
  while ((*current != NULL) && (*current != n_ptr)) {
    int comparison = (*current)->compare(n_ptr->data, (*current)->data);

    if (comparison <= 0) {
      current = &(*current)->left_child;
    }

    if (comparison > 0) {
      current = &(*current)->right_child;
    }
  }

  if (*current == NULL) {
    return;
  }

  node_t *trash = *current;

  if ((trash->left_child == NULL) && (trash->right_child == NULL)) {
    *current = NULL;
  }
  else if (trash->right_child == NULL) {
    *current = trash->left_child;
  }
  else if (trash->left_child == NULL) {
    *current = trash->right_child;
  }
  else {
    node_t **left_rightmost = &trash->left_child;
    while ((*left_rightmost)->right_child != NULL) {
      left_rightmost = &(*left_rightmost)->right_child;
    }

    (*left_rightmost)->right_child = trash->right_child;
    *current = trash->left_child;
  }

  trash->left_child = NULL;
  trash->right_child = NULL;
  delete_node(&trash);
  return;
} /* remove_node() */

/*
 * Function to allocate a new spellbook_t and initialize its fields using the
 * arguments provided.
 */

void create_spellbook(void **d_ptr, const char *title, int spell_count,
                      float arcane_density, int year_written) {
  assert(d_ptr != NULL);
  assert(*d_ptr == NULL);
  assert(title != NULL);

  spellbook_t *spellbook = malloc(sizeof(spellbook_t));
  assert(spellbook != NULL);

  spellbook->title = malloc(strlen(title) + 1);
  assert(spellbook->title != NULL);

  strcpy(spellbook->title, title);
  spellbook->spell_count = spell_count;
  spellbook->arcane_density = arcane_density;
  spellbook->year_written = year_written;

  *d_ptr = spellbook;

  return;
} /* create_spellbook() */

/*
 * Function to allocate a new ai_core_t and initialize its fields using the
 * arguments provided.
 */

void create_ai_core(void **d_ptr, const char *model_id, float processor_speed,
                    int num_algorithms, int firmware_version) {
  assert(d_ptr != NULL);
  assert(*d_ptr == NULL);
  assert(model_id != NULL);

  ai_core_t *ai_core = malloc(sizeof(ai_core_t));
  assert(ai_core != NULL);

  ai_core->model_id = malloc(strlen(model_id) + 1);
  assert(ai_core->model_id != NULL);

  strcpy(ai_core->model_id, model_id);
  ai_core->processor_speed = processor_speed;
  ai_core->num_algorithms = num_algorithms;
  ai_core->firmware_version = firmware_version;

  *d_ptr = ai_core;

  return;
} /* create_ai_core() */

/*
 * Function to vast the void * back to a spellbook_t *, free any dynamically
 * allocated members, then free the structure itself. Set the pointer to NULL.
 */

void delete_spellbook(void **d_ptr) {
  assert(d_ptr != NULL);
  assert(*d_ptr != NULL);

  spellbook_t *spellbook = (spellbook_t *) *d_ptr;

  free(spellbook->title);
  spellbook->title = NULL;

  free(spellbook);
  spellbook = NULL;

  *d_ptr = NULL;

  return;
} /* delete_spellbook() */

/*
 * Function to vast the void * back to a ai_core_t *, free any dynamically
 * allocated members, then free the structure itself. Set the pointer to NULL.
 */

void delete_ai_core(void **d_ptr) {
  assert(d_ptr != NULL);
  assert(*d_ptr != NULL);

  ai_core_t *ai_core = (ai_core_t *) *d_ptr;

  free(ai_core->model_id);
  ai_core->model_id = NULL;

  free(ai_core);
  ai_core = NULL;

  *d_ptr = NULL;

  return;
} /* delete_ai_core() */

/*
 * Function to compare two spellbooks using the following formula:
 * arcane_density * spell_count / (CURRENT_YEAR - year_written + 1).
 */

int compare_spellbooks(void *d_ptr_1, void *d_ptr_2) {
  assert(d_ptr_1 != NULL);
  assert(d_ptr_2 != NULL);

  spellbook_t *spellbook_1 = (spellbook_t *) d_ptr_1;
  spellbook_t *spellbook_2 = (spellbook_t *) d_ptr_2;

  float spellbook_arcane_1 = spellbook_1->arcane_density *
      spellbook_1->spell_count / (CURRENT_YEAR -
      spellbook_1->year_written + 1);
  float spellbook_arcane_2 = spellbook_2->arcane_density *
      spellbook_2->spell_count / (CURRENT_YEAR -
      spellbook_2->year_written + 1);

  if (spellbook_arcane_1 > spellbook_arcane_2) {
    return 1;
  }

  if (spellbook_arcane_1 < spellbook_arcane_2) {
    return -1;
  }

  return 0;
} /* compare_spellbooks() */

/*
 * Function to compare two AI Cores using the following formula:
 * processor_speed * num_algorithms / (CURRENT_YEAR - firmware_version + 1).
 */

int compare_ai_cores(void *d_ptr_1, void *d_ptr_2) {
  assert(d_ptr_1 != NULL);
  assert(d_ptr_2 != NULL);

  ai_core_t *ai_core_1 = (ai_core_t *) d_ptr_1;
  ai_core_t *ai_core_2 = (ai_core_t *) d_ptr_2;

  float ai_core_efficiency_1 = ai_core_1->processor_speed *
      ai_core_1->num_algorithms / (CURRENT_YEAR -
      ai_core_1->firmware_version + 1);
  float ai_core_efficiency_2 = ai_core_2->processor_speed *
      ai_core_2->num_algorithms / (CURRENT_YEAR -
      ai_core_2->firmware_version + 1);

  if (ai_core_efficiency_1 > ai_core_efficiency_2) {
    return 1;
  }

  if (ai_core_efficiency_1 < ai_core_efficiency_2) {
    return -1;
  }

  return 0;
} /* compare_ai_cores() */

