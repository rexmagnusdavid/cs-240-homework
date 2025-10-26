/*
 * Homework 9
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw9.h"

#include <assert.h>
#include <malloc_debug.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define NORTH_MIN (-100)
#define NORTH_MAX (100)
#define WEST_MIN (-20)
#define WEST_MAX (280)
#define INSUFFICIENT_STOCKPILE (-1)

/*
 * Description
 * Gets a wagon from name.
 *
 * Parameters
 * - head: The head wagon
 * - name: The name of the wagon
 */

covered_wagon_t *get_wagon_from_name(covered_wagon_t *head, char *name) {
  for (covered_wagon_t *wagon = head; wagon != NULL;
      wagon = wagon->next_covered_wagon) {
    if (strcmp(name, wagon->name) != 0) {
      continue;
    }

    return wagon;
  }

  return NULL;
} /* get_wagon_from_name() */

/*
 * Description
 * Gets a fort from location.
 *
 * Parameters
 * - head: The head fort
 * - distance_north: The distance north
 * - distance_west: The distance west
 */

fort_t *get_fort_from_location(fort_t *head, int distance_north,
                               int distance_west) {
  for (fort_t *fort = head; fort != NULL; fort = fort->next_fort) {
    if (distance_north != (int) (fort->distance_north)) {
      continue;
    }

    if (distance_west != (int) (fort->distance_west)) {
      continue;
    }

    return fort;
  }

  return NULL;
} /* get_fort_from_location() */

/*
 * Description
 * Removes a resource from a resource list.
 *
 * Parameters
 * - head: The head of the resource list
 * - resource: The resource to be removed
 */

void remove_resource(resource_t **resource_ptr, resource_t *resource) {
  if (resource == NULL) {
    return;
  }

  if (*resource_ptr == resource) {
    *resource_ptr = resource->next_resource;
  }

  if (resource->prev_resource != NULL) {
    resource->prev_resource->next_resource = resource->next_resource;
  }

  if (resource->next_resource != NULL) {
    resource->next_resource->prev_resource = resource->prev_resource;
  }

  resource->prev_resource = NULL;
  resource->next_resource = NULL;

  free(resource);

  return;
} /* remove_resource() */

/*
 * Description
 * Removes a wagon from a wagon list.
 *
 * Parameters
 * - wagon: The wagon to be removed
 */

void remove_wagon(covered_wagon_t *wagon) {
  if (wagon == NULL) {
    return;
  }

  if (wagon->prev_covered_wagon != NULL) {
    wagon->prev_covered_wagon->next_covered_wagon = wagon->next_covered_wagon;
  }

  if (wagon->next_covered_wagon != NULL) {
    wagon->next_covered_wagon->prev_covered_wagon = wagon->prev_covered_wagon;
  }

  free(wagon->name);
  free(wagon);

  return;
} /* remove_wagon() */

/*
 * Description
 * Gets the distance between two forts.
 *
 * Parameters
 * - fort1: The first fort
 * - fort2: The second fort
 */

float get_distance(fort_t *fort1, fort_t *fort2) {
  return sqrt(
      pow(fort1->distance_north - fort2->distance_north, 2) +
      pow(fort1->distance_west - fort2->distance_west, 2));
} /* get_distance() */

/*
 * Description
 * Checks if a wagon can travel a certain distance.
 *
 * Parameters
 * - wagon: The wagon
 * - distance: The distance
 */

int check_distance(covered_wagon_t *wagon, float distance) {
  float water_needed = ((WATER_PER_AD_PER_DIS * wagon->num_adults) +
      (WATER_PER_CH_PER_DIS * wagon->num_children)) * (int) distance;
  float food_needed = ((FOOD_PER_AD_PER_DIS * wagon->num_adults) +
      (FOOD_PER_CH_PER_DIS * wagon->num_children)) * (int) distance;
  float medicine_needed = ((MEDICINE_PER_AD_PER_DIS * wagon->num_adults) +
      (MEDICINE_PER_CH_PER_DIS * wagon->num_children)) * (int) distance;

  if (water_needed > wagon->water_reserves) {
    return INSUFFICIENT_STOCKPILE;
  }

  if (food_needed > wagon->food_reserves) {
    return INSUFFICIENT_STOCKPILE;
  }

  if (medicine_needed > wagon->medicine_reserves) {
    return INSUFFICIENT_STOCKPILE;
  }

  wagon->water_reserves -= water_needed;
  wagon->food_reserves -= food_needed;
  wagon->medicine_reserves -= medicine_needed;

  return OK;
} /* check_distance() */

/*
 * Description
 * Moves a wagon between two forts.
 *
 * Parameters
 * - wagon: The wagon
 * - fort1: The first fort
 * - fort2: The second fort
 */

int move_wagon(covered_wagon_t *wagon, fort_t *fort1, fort_t *fort2) {
  for (covered_wagon_t *current = fort1->covered_wagon_list; current != NULL;
      current = current->next_covered_wagon) {
    if (strcmp(wagon->name, current->name) == 0) {
      if (current == fort1->covered_wagon_list) {
        fort1->covered_wagon_list = current->next_covered_wagon;
      }

      if (current->prev_covered_wagon != NULL) {
        current->prev_covered_wagon->next_covered_wagon =
            current->next_covered_wagon;
      }

      if (current->next_covered_wagon != NULL) {
        current->next_covered_wagon->prev_covered_wagon =
            current->prev_covered_wagon;
      }

      break;
    }
  }

  wagon->prev_covered_wagon = NULL;
  wagon->next_covered_wagon = NULL;

  if (fort2->covered_wagon_list == NULL) {
    fort2->covered_wagon_list = wagon;

    return OK;
  }

  for (covered_wagon_t *current = fort2->covered_wagon_list; current != NULL;
      current = current->next_covered_wagon) {
    if (strcmp(wagon->name, current->name) < 0) {
      if (current == fort2->covered_wagon_list) {
        fort2->covered_wagon_list = wagon;
      }

      wagon->prev_covered_wagon = current->prev_covered_wagon;
      if (wagon->prev_covered_wagon != NULL) {
        wagon->prev_covered_wagon->next_covered_wagon = wagon;
      }

      wagon->next_covered_wagon = current;
      if (wagon->next_covered_wagon != NULL) {
        wagon->next_covered_wagon->prev_covered_wagon = wagon;
      }

      break;
    }

    if (current->next_covered_wagon == NULL) {
      wagon->prev_covered_wagon = current;
      wagon->prev_covered_wagon->next_covered_wagon = wagon;

      wagon->next_covered_wagon = NULL;

      break;
    }
  }

  return OK;
} /* move_wagon() */

/*
 * Description
 * Establishes a brand new fort.
 *
 * Parameters
 * - name: The name of the fort
 * - overrun_by_bandits: Indicates if the fort has been overrun by bandits
 * - distance_north: The distance north
 * - distance_west: The distance west
 * - fort_ptr: A pointer to a pointer to NULL
 */

void build_fort(char *name, int overrun_by_bandits, float distance_north,
                float distance_west, fort_t **fort_ptr) {
  assert(name != NULL);
  assert(distance_north >= NORTH_MIN);
  assert(distance_north <= NORTH_MAX);
  assert(distance_west >= WEST_MIN);
  assert(distance_west <= WEST_MAX);
  assert(fort_ptr != NULL);
  assert(*fort_ptr == NULL);

  fort_t *fort = malloc(sizeof(fort_t));
  assert(fort != NULL);

  fort->name = malloc(strlen(name) + 1);
  assert(fort->name != NULL);

  strcpy(fort->name, name);
  fort->overrun_by_bandits = overrun_by_bandits;
  fort->distance_north = distance_north;
  fort->distance_west = distance_west;
  fort->resource_list = NULL;
  fort->covered_wagon_list = NULL;
  fort->next_fort = NULL;
  fort->prev_fort = NULL;

  *fort_ptr = fort;

  return;
} /* build_fort() */

/*
 * Description
 * Inserts a fort into a doubly-linked list.
 *
 * Parameters
 * - fort_ptr: A pointer to a pointer to a fort
 * - fort: A pointer to the fort
 */

int chart_fort(fort_t **fort_ptr, fort_t *fort) {
  assert(fort_ptr != NULL);
  assert(fort != NULL);

  if (*fort_ptr == NULL) {
    *fort_ptr = fort;
    return OK;
  }

  if (get_fort_from_location(*fort_ptr, fort->distance_north,
      fort->distance_west) != NULL) {
    return INVALID_LOCATION;
  }

  for (fort_t *current = *fort_ptr; current != NULL;
      current = current->next_fort) {
    if ((int) current->distance_west == (int) fort->distance_west) {
      if ((int) current->distance_north > (int) fort->distance_north) {
        fort->prev_fort = current->prev_fort;
        if (fort->prev_fort != NULL) {
          fort->prev_fort->next_fort = fort;
        }

        fort->next_fort = current;
        if (fort->next_fort != NULL) {
          fort->next_fort->prev_fort = fort;
        }

        if (fort->prev_fort == NULL) {
          *fort_ptr = fort;
        }

        break;
      }
    }

    if ((int) current->distance_west > (int) fort->distance_west) {
      fort->prev_fort = current->prev_fort;
      if (fort->prev_fort != NULL) {
        fort->prev_fort->next_fort = fort;
      }

      fort->next_fort = current;
      if (fort->next_fort != NULL) {
        fort->next_fort->prev_fort = fort;
      }

      if (fort->prev_fort == NULL) {
        *fort_ptr = fort;
      }

      break;
    }

    if (current->next_fort == NULL) {
      fort->prev_fort = current;
      fort->prev_fort->next_fort = fort;

      fort->next_fort = NULL;

      break;
    }
  }

  return OK;
} /* chart_fort() */

/*
 * Description
 * Inserts a new resource to the front of the fort's list of resources.
 *
 * Parameters
 * - fort: A pointer to the fort
 * - resource_type: The type of the resource
 * - weight: The weight of the resource
 */

void add_resource(fort_t *fort, enum resource_types_t resource_type,
                  float weight) {
  assert(fort != NULL);
  assert((resource_type == WATER) || (resource_type == FOOD) ||
      (resource_type == MEDICINE));
  assert(weight > 0.0);

  resource_t *resource = malloc(sizeof(resource_t));
  assert(resource != NULL);

  resource->resource_type = resource_type;
  resource->weight = weight;

  if (fort->resource_list != NULL) {
    fort->resource_list->prev_resource = resource;
  }

  resource->next_resource = fort->resource_list;
  resource->prev_resource = NULL;

  fort->resource_list = resource;

  return;
} /* add_resource() */

/*
 * Description
 * Allocates and populates a new wagon structure and adds it to the fort.
 *
 * Parameters
 * - name: The name of the wagon
 * - num_adults: The number of adults in the wagon
 * - num_children: The number of children in the wagon
 * - max_capacity: The maximum capacity of the wagon
 * - fort: A pointer to the fort
 */

void construct_wagon(char *name, int num_adults, int num_children,
                     float max_capacity, fort_t *fort) {
  assert(name != NULL);
  assert(num_adults > 0);
  assert(num_children >= 0);
  assert(max_capacity > 0.0);
  assert(fort != NULL);

  covered_wagon_t *wagon = malloc(sizeof(covered_wagon_t));
  assert(wagon != NULL);

  wagon->name = malloc(strlen(name) + 1);
  assert(wagon->name != NULL);

  strcpy(wagon->name, name);
  wagon->num_adults = num_adults;
  wagon->num_children = num_children;
  wagon->max_capacity = max_capacity;
  wagon->water_reserves = 0.0;
  wagon->food_reserves = 0.0;
  wagon->medicine_reserves = 0.0;

  if (fort->covered_wagon_list == NULL) {
    fort->covered_wagon_list = wagon;
    wagon->prev_covered_wagon = NULL;
    wagon->next_covered_wagon = NULL;

    return;
  }

  for (covered_wagon_t *current = fort->covered_wagon_list; current != NULL;
      current = current->next_covered_wagon) {
    if (strcmp(name, current->name) < 0) {
      wagon->prev_covered_wagon = current->prev_covered_wagon;
      if (wagon->prev_covered_wagon != NULL) {
        wagon->prev_covered_wagon->next_covered_wagon = wagon;
      }

      wagon->next_covered_wagon = current;
      if (wagon->next_covered_wagon != NULL) {
        wagon->next_covered_wagon->prev_covered_wagon = wagon;
      }

      if (wagon->prev_covered_wagon == NULL) {
        fort->covered_wagon_list = wagon;
      }

      return;
    }

    if (current->next_covered_wagon == NULL) {
      wagon->prev_covered_wagon = current;
      wagon->prev_covered_wagon->next_covered_wagon = wagon;

      wagon->next_covered_wagon = NULL;

      return;
    }
  }

  return;
} /* construct_wagon() */

/*
 * Description
 * Collects resources from a fort and moves them to the reserves of a wagon.
 *
 * Parameters
 * - fort: A pointer to the fort
 * - name: The name of the wagon
 */

float collect_resources(fort_t *fort, char *name) {
  assert(fort != NULL);
  assert(name != NULL);

  covered_wagon_t *wagon = get_wagon_from_name(fort->covered_wagon_list,
      name);
  if (wagon == NULL) {
    return NO_SUCH_WAGON;
  }

  float heaviest_water_weight = 0.0;
  float heaviest_food_weight = 0.0;
  float heaviest_medicine_weight = 0.0;

  resource_t *heaviest_water = NULL;
  resource_t *heaviest_food = NULL;
  resource_t *heaviest_medicine = NULL;
  for (resource_t *current = fort->resource_list; current != NULL;
      current = current->next_resource) {
    if (current->resource_type == WATER) {
      if (current->weight > wagon->max_capacity - wagon->water_reserves) {
        continue;
      }

      if (current->weight <= heaviest_water_weight) {
        continue;
      }

      heaviest_water_weight = current->weight;
      heaviest_water = current;
    }

    if (current->resource_type == FOOD) {
      if (current->weight > wagon->max_capacity - wagon->food_reserves) {
        continue;
      }

      if (current->weight <= heaviest_food_weight) {
        continue;
      }

      heaviest_food_weight = current->weight;
      heaviest_food = current;
    }

    if (current->resource_type == MEDICINE) {
      if (current->weight > wagon->max_capacity - wagon->medicine_reserves) {
        continue;
      }

      if (current->weight <= heaviest_medicine_weight) {
        continue;
      }

      heaviest_medicine_weight = current->weight;
      heaviest_medicine = current;
    }
  }

  wagon->water_reserves += heaviest_water_weight;
  wagon->food_reserves += heaviest_food_weight;
  wagon->medicine_reserves += heaviest_medicine_weight;

  remove_resource(&(fort->resource_list), heaviest_water);
  remove_resource(&(fort->resource_list), heaviest_food);
  remove_resource(&(fort->resource_list), heaviest_medicine);

  return heaviest_water_weight + heaviest_food_weight +
      heaviest_medicine_weight;
} /* collect_resources() */

/*
 * Description
 * Deallocates a fort and removes it from the list.
 *
 * Parameters
 * - fort_ptr: A pointer to a pointer to a fort
 */

void demolish_fort(fort_t **fort_ptr) {
  assert(fort_ptr != NULL);
  assert(*fort_ptr != NULL);

  fort_t *fort = *fort_ptr;
  while ((*fort_ptr)->prev_fort != NULL) {
    *fort_ptr = (*fort_ptr)->prev_fort;
  }

  if (*fort_ptr == fort) {
    *fort_ptr = fort->next_fort;
  }

  if (fort->prev_fort != NULL) {
    fort->prev_fort->next_fort = fort->next_fort;
  }

  if (fort->next_fort != NULL) {
    fort->next_fort->prev_fort = fort->prev_fort;
  }

  while (fort->resource_list != NULL) {
    resource_t *next = fort->resource_list->next_resource;
    remove_resource(&(fort->resource_list), fort->resource_list);
    fort->resource_list = next;
  }

  while (fort->covered_wagon_list != NULL) {
    covered_wagon_t *next = fort->covered_wagon_list->next_covered_wagon;
    remove_wagon(fort->covered_wagon_list);
    fort->covered_wagon_list = next;
  }

  free(fort->name);
  free(fort);

  return;
} /* demolish_fort() */

/*
 * Description
 * Searches through the list of forts and removes any fort that has been
 * overrun by bandits.
 *
 * Parameters
 * - fort_ptr: A pointer to a pointer to a fort
 */

int overrun_forts(fort_t **fort_ptr) {
  assert(fort_ptr != NULL);
  assert(*fort_ptr != NULL);

  while ((*fort_ptr)->prev_fort != NULL) {
    *fort_ptr = (*fort_ptr)->prev_fort;
  }

  int count = 0;
  fort_t *current = *fort_ptr;
  while (current != NULL) {
    fort_t *next = current->next_fort;

    if (current->overrun_by_bandits != 0) {
      count++;
      demolish_fort(&current);
      *fort_ptr = current;
    }

    current = next;
  }

  return count;
} /* overrun_forts() */

/*
 * Description
 * Simulates the journey of our brave pioneers travelling westward until the
 * bandits catch up.
 *
 * Parameters
 * - fort_ptr: A pointer to a pointer to a fort
 * - name: The name of the wagon
 */

float manifest_destiny(fort_t **fort_ptr, char *name) {
  assert(fort_ptr != NULL);
  assert(*fort_ptr != NULL);
  assert(name != NULL);

  covered_wagon_t *wagon = get_wagon_from_name((*fort_ptr)->covered_wagon_list,
      name);
  if (wagon == NULL) {
    return NO_SUCH_WAGON;
  }

  float total_distance = 0.0;
  while (*fort_ptr != NULL) {
    fort_t *next = (*fort_ptr)->next_fort;
    if (next == NULL) {
      break;
    }

    if ((*fort_ptr)->overrun_by_bandits == 0) {
      collect_resources(*fort_ptr, wagon->name);
    }

    float distance = get_distance(*fort_ptr, next);
    if (check_distance(wagon, distance) != OK) {
      break;
    }

    move_wagon(wagon, *fort_ptr, next);
    total_distance += distance;
    *fort_ptr = next;
  }

  if ((*fort_ptr)->overrun_by_bandits != 0) {
    return EATEN_BY_SASQUATCH;
  }

  return total_distance;
} /* manifest_destiny() */

/*
 * Description
 * Reserves the fort doubly-linked list.
 *
 * Parameters
 * - fort_ptr: A pointer to a pointer to a fort
 */

void unmanifest_destiny(fort_t **fort_ptr) {
  assert(fort_ptr != NULL);
  assert(*fort_ptr != NULL);

  while ((*fort_ptr)->prev_fort != NULL) {
    *fort_ptr = (*fort_ptr)->prev_fort;
  }

  while (*fort_ptr != NULL) {
    fort_t *prev = (*fort_ptr)->prev_fort;
    fort_t *next = (*fort_ptr)->next_fort;

    (*fort_ptr)->prev_fort = next;
    (*fort_ptr)->next_fort = prev;

    if (next == NULL) {
      break;
    }

    *fort_ptr = next;
  }

  return;
} /* unmanifest_destiny() */
