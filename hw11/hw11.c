/*
 * Homework 11
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw11.h"

#include <assert.h>
#include <malloc_debug.h>
#include <stdio.h>
#include <string.h>

/*
 * Description
 * Allocates and initializes a new ring_t structure representing a web ring.
 *
 * Parameters
 * - ring_name: The name of the ring
 */

ring_t *create_ring(char *ring_name) {
  assert(ring_name != NULL);

  ring_t *ring = malloc(sizeof(ring_t));
  assert(ring != NULL);

  ring->ring_name = malloc(strlen(ring_name) + 1);
  assert(ring->ring_name != NULL);

  strcpy(ring->ring_name, ring_name);
  ring->site_list = NULL;
  ring->left = NULL;
  ring->right = NULL;

  return ring;
} /* create_ring() */

/*
 * Description
 * Gets the head of a site_list.
 *
 * Parameters
 * - site_list: A pointer to a site in a list of sites
 */

site_t *get_head_site(site_t *site_list) {
  if (site_list == NULL) {
    return NULL;
  }

  site_t *current = site_list;
  site_t *previous = site_list->prev_site;

  if (previous == current) {
    return current;
  }

  while (1) {
    if (strlen(previous->site_name) > strlen(current->site_name)) {
      break;
    }

    if ((strlen(previous->site_name) == strlen(current->site_name)) &&
        (strcmp(previous->site_name, current->site_name) > 0)) {
      break;
    }

    current = previous;
    previous = previous->prev_site;
  }

  return current;
} /* get_head_site() */

/*
 * Description
 * Allocates and inserts a new site_t node into the given ring's site list.
 *
 * Parameters
 * - ring: The ring to insert the site into
 * - site_name: The name of the site
 */

void add_site_to_ring(ring_t *ring, char *site_name) {
  assert(ring != NULL);
  assert(site_name != NULL);

  site_t *site = malloc(sizeof(site_t));
  assert(site != NULL);

  site->site_name = malloc(strlen(site_name) + 1);
  assert(site->site_name != NULL);

  strcpy(site->site_name, site_name);

  if (ring->site_list == NULL) {
    ring->site_list = site;
    site->prev_site = site;
    site->next_site = site;

    return;
  }

  site_t *head = get_head_site(ring->site_list);

  site_t *previous = head->prev_site;
  site_t *current = head;
  do {
    if (strlen(site->site_name) < strlen(current->site_name)) {
      break;
    }

    if ((strlen(site->site_name) == strlen(current->site_name)) &&
        (strcmp(site->site_name, current->site_name) < 0)) {
      break;
    }

    previous = current;
    current = current->next_site;
  } while (current != head);

  site->prev_site = previous;
  previous->next_site = site;

  site->next_site = current;
  current->prev_site = site;

  ring->site_list = get_head_site(head);

  return;
} /* add_site_to_ring() */

/*
 * Description
 * Inserts the new_ring into the BST rooted at root based on lexicographical
 * order of ring_name.
 *
 * Parameters
 * - root: A double pointer to the head of the BST to insert the ring into
 * - new_ring: The ring
 */

void insert_ring(ring_t **root, ring_t *new_ring) {
  assert(root != NULL);
  assert(new_ring != NULL);

  if (*root == NULL) {
    *root = new_ring;
    return;
  }

  if (strcmp(new_ring->ring_name, (*root)->ring_name) < 0) {
    if ((*root)->left == NULL) {
      (*root)->left = new_ring;
      return;
    }

    insert_ring(&(*root)->left, new_ring);
  }

  if (strcmp(new_ring->ring_name, (*root)->ring_name) > 0) {
    if ((*root)->right == NULL) {
      (*root)->right = new_ring;
      return;
    }

    insert_ring(&(*root)->right, new_ring);
  }

  return;
} /* insert_ring() */

/*
 * Description
 * Counts the number of sites in a ring.
 *
 * Parameters
 * - ring: The ring
 */

int get_site_count(ring_t *ring) {
  int sites = 0;

  if (ring == NULL) {
    return sites;
  }

  if (ring->site_list != NULL) {
    site_t *current = ring->site_list;

    do {
      sites++;

      current = current->next_site;
    } while (current != ring->site_list);
  }

  return sites;
} /* get_site_count() */

/*
 * Description
 * Deletes all sites in a list.
 *
 * Parameters
 * - head: The head of the list to delete
 */

void free_site_list(site_t *head) {
  if (head == NULL) {
    return;
  }

  site_t *current = head->next_site;
  while (current != head) {
    site_t *next = current->next_site;

    free(current->site_name);
    free(current);
    current = NULL;

    current = next;
  }

  free(head->site_name);
  free(head);
  head = NULL;
} /* free_site_list() */

/*
 * Description
 * Delete a ring, handling the cases defined by the homework packet.
 *
 * Parameters
 * - ring: The ring to delete
 */

ring_t *free_ring(ring_t *ring) {
  if (ring == NULL) {
    return NULL;
  }

  if ((ring->left == NULL) && (ring->right == NULL)) {
    free_site_list(ring->site_list);
    free(ring->ring_name);
    free(ring);
    ring = NULL;

    return NULL;
  }

  if (ring->left == NULL) {
    ring_t *right = ring->right;

    free_site_list(ring->site_list);
    free(ring->ring_name);
    free(ring);
    ring = NULL;

    return right;
  }

  if (ring->right == NULL) {
    ring_t *left = ring->left;

    free_site_list(ring->site_list);
    free(ring->ring_name);
    free(ring);
    ring = NULL;

    return left;
  }

  ring_t *parent = ring;
  ring_t *current = ring->right;
  while (current->left != NULL) {
    parent = current;
    current = current->left;
  }

  free_site_list(ring->site_list);
  free(ring->ring_name);

  ring->site_list = current->site_list;
  ring->ring_name = malloc(strlen(current->ring_name) + 1);
  assert(ring->ring_name != NULL);

  strcpy(ring->ring_name, current->ring_name);

  if (parent == ring) {
    ring->right = current->right;
  }
  else {
    parent->left = current->right;
  }

  free(current->ring_name);
  free(current);
  return ring;
} /* free_ring() */

/*
 * Description
 * Traverses the BST and removes any rings with fewer than min_sites.
 *
 * Parameters
 * - root: A double pointer to the head of the BST
 * - min_sites: The minimum number of sites
 */

int purge_small_rings(ring_t **root, int min_sites) {
  assert(root != NULL);
  assert(min_sites >= 0);

  if (*root == NULL) {
    return 0;
  }

  int purged_sites = 0;

  purged_sites += purge_small_rings(&(*root)->left, min_sites);
  purged_sites += purge_small_rings(&(*root)->right, min_sites);

  if (get_site_count(*root) < min_sites) {
    *root = free_ring(*root);
    purged_sites++;
  }

  return purged_sites;
} /* purge_small_rings() */

/*
 * Description
 * Traverses the entire BST rooted at root and scans each ring's site_list to
 * remove any sites that is flagged with a word.
 *
 * Parameters
 * - root: The root ring
 * - flag_word: The flag to remove
 */

int delete_dead_links(ring_t *root, char *flag_word) {
  assert(root != NULL);
  assert(flag_word != NULL);

  int removed_sites = 0;

  if (root->left != NULL) {
    removed_sites += delete_dead_links(root->left, flag_word);
  }

  if (root->right != NULL) {
    removed_sites += delete_dead_links(root->right, flag_word);
  }

  if (root->site_list == NULL) {
    return removed_sites;
  }

  int sites = get_site_count(root);

  site_t *current = root->site_list;
  for (int i = 0; i < sites; i++) {
    site_t *next = current->next_site;

    if (strstr(current->site_name, flag_word) != NULL) {
      removed_sites++;

      if (current->next_site == current) {
        free(current->site_name);
        free(current);
        current = NULL;

        break;
      }

      current->prev_site->next_site = current->next_site;
      current->next_site->prev_site = current->prev_site;

      free(current->site_name);
      free(current);
      current = NULL;
    }

    current = next;
  }

  root->site_list = get_head_site(current);

  return removed_sites;
} /* delete_dead_links() */

/*
 * Description
 * Computes the total number of sites across all rings in the BST.
 *
 * Parameters
 * - root: The root ring
 */

int total_surf_chain_length(ring_t *root) {
  assert(root != NULL);

  int total_sites = get_site_count(root);

  if (root->left != NULL) {
    total_sites += total_surf_chain_length(root->left);
  }

  if (root->right != NULL) {
    total_sites += total_surf_chain_length(root->right);
  }

  return total_sites;
} /* total_surf_chain_length() */

/*
 * Description
 * Traverses the BST rooted at root and identifies rings with fewer than
 * min_sites sites, scavenging sites from one of its child rings.
 *
 * Parameters
 * - root: The root ring
 * - min_sites: The minimum number of sites
 */

int scavenge_neighboring_rings(ring_t *root, int min_sites) {
  assert(root != NULL);
  assert(min_sites >= 0);

  int scavenged_sites = 0;

  if (root->left != NULL) {
    scavenged_sites += scavenge_neighboring_rings(root->left, min_sites);
  }

  if (root->right != NULL) {
    scavenged_sites += scavenge_neighboring_rings(root->right, min_sites);
  }

  int missing_sites = min_sites - get_site_count(root);

  ring_t *child_to_scavenge = root->left;
  if (get_site_count(root->left) < get_site_count(root->right)) {
    child_to_scavenge = root->right;
  }

  if (child_to_scavenge == NULL) {
    return scavenged_sites;
  }

  if (get_site_count(child_to_scavenge) - missing_sites < min_sites) {
    return scavenged_sites;
  }

  site_t *current = get_head_site(child_to_scavenge->site_list);
  for (int i = 0; i < missing_sites; i++) {
    add_site_to_ring(root, current->site_name);
    scavenged_sites++;

    site_t *next = current->next_site;

    current->prev_site->next_site = current->next_site;
    current->next_site->prev_site = current->prev_site;

    free(current->site_name);
    free(current);
    current = NULL;

    current = next;
  }

  child_to_scavenge->site_list = get_head_site(current);

  return scavenged_sites;
} /* scavenge_neighboring_rings() */

/*
 * Description
 * Deallocates the entire BST representing the web ring network.
 *
 * Parameters
 * - root: A double pointer to the head of the BST
 */

void delete_network(ring_t **root) {
  assert(root != NULL);
  if (*root == NULL) {
    return;
  }

  delete_network(&(*root)->left);
  delete_network(&(*root)->right);

  free_site_list((*root)->site_list);
  free((*root)->ring_name);
  free(*root);
  *root = NULL;

  return;
} /* delete_network() */
