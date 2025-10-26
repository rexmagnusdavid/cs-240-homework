/*
 * Homework 13
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include <stdio.h>
#include <stdlib.h>

#include "graphics.h"
#include "object.h"

#define COLOR_HEX_LEN (8)

/*
 * Reads an object representation in from a file and dynamically allocates an
 * object structure to hold it. Returns a pointer to the dynamically-allocted
 * object or NULL if any error occurs.
 */

object *read_object(const char *filename) {
  if (!filename) {
    return NULL;
  }

  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return NULL;
  }

  char name_char = fgetc(file);
  while ((name_char != EOF) && (name_char != '\n')) {
    name_char = fgetc(file);
  }

  int number_of_points = 0;
  int number_of_polygons = 0;
  if (fscanf(file, "%d %d", &number_of_points, &number_of_polygons) != 2) {
    fclose(file);
    file = NULL;

    return NULL;
  }

  object *obj = calloc(1, sizeof(object));

  obj->points = calloc(number_of_points, sizeof(vector));

  obj->polygons = calloc(number_of_polygons, sizeof(polygon));

  obj->num_points = number_of_points;
  obj->num_polygons = number_of_polygons;

  int index_base = -1;
  for (int i = 0; i < number_of_points; i++) {
    int sequence_index = 0;
    double x = 0;
    double y = 0;
    double z = 0;
    if (fscanf(file, "%d %lf %lf %lf", &sequence_index, &x, &y, &z) != 4) {
      free_object(obj);

      fclose(file);
      file = NULL;

      return NULL;
    }

    obj->points[i].arr[0] = x;
    obj->points[i].arr[1] = y;
    obj->points[i].arr[2] = z;

    if (i == 0) {
      index_base = (sequence_index == 0 ? 0 : 1);
    }
  }

  for (int i = 0; i < number_of_polygons; i++) {
    char color[COLOR_HEX_LEN] = "";
    int number_of_points_in_polygon = 0;
    if (fscanf(file, " %*s %7s %d", color, &number_of_points_in_polygon) != 2) {
      free_object(obj);

      fclose(file);
      file = NULL;

      return NULL;
    }

    obj->polygons[i].point_arr =
      calloc(number_of_points_in_polygon, sizeof(vector *));

    obj->polygons[i].num_points =
        number_of_points_in_polygon;

    name_to_rgb(color,
        &obj->polygons[i].r,
        &obj->polygons[i].g,
        &obj->polygons[i].b);

    for (int j = 0; j < number_of_points_in_polygon; j++) {
      int point_index = 0;
      if (fscanf(file, " %d", &point_index) != 1) {
        free_object(obj);

        fclose(file);
        file = NULL;

        return NULL;
      }

      obj->polygons[i].point_arr[j] = &obj->points[point_index - index_base];
    }
  }

  fclose(file);
  file = NULL;

  return obj;
} /* read_object() */

/*
 * De-allocates an object and everything that it points to.
 */

void free_object(object *obj) {
  if (obj == NULL) {
    return;
  }

  for (int i = 0; i < obj->num_polygons; i++) {
    free(obj->polygons[i].point_arr);
  }

  free(obj->polygons);
  free(obj->points);
  free(obj);
  obj = NULL;
} /* free_object() */

