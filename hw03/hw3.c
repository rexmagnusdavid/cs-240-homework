/*
 * Homework 3
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw3.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_VIN_LEN (17)
#define MAX_RATING (10)
#define MONTHS_IN_YEAR (12)
#define DAYS_IN_MONTH (30)

char g_rental_history[MAX_RENTALS][3][MAX_BUF_LEN] = {};
char g_vehicle_info[MAX_RENTALS][3][MAX_BUF_LEN] = {};
float g_rental_stats[MAX_RENTALS][4] = {};
int g_rental_count = 0;

/*
 * Description
 * Closes a file and sets the pointer to NULL.
 *
 * Parameters
 * - file: The file to close
 */

int close_file(FILE *file) {
  fclose(file);
  file = NULL;

  return OK;
} /* close_file() */

/*
 * Description
 * Converts a date into the number of days since 0001-1-1 for comparison.
 *
 * Parameters
 * - date: The date in ISO 8601 format
 */

int convert_date(char *date) {
  int year = 0;
  int month = 0;
  int day = 0;

  sscanf(date, "%d-%d-%d", &year, &month, &day);

  return year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
      (month--) * DAYS_IN_MONTH +
      (day--);
} /* convert_date() */

/*
 * Description
 * Checks a date to ensure it is within acceptable ranges.
 *
 * Parameters
 * - date: The date to check in ISO 8601 format
 */

int check_date(char *date) {
  int year = 0;
  int month = 0;
  int day = 0;

  int match = sscanf(date, "%d-%d-%d", &year, &month, &day);

  if (match < 3) {
    return BAD_DATA;
  }

  if ((year < MIN_YEAR) || (year > MAX_YEAR)) {
    return BAD_DATA;
  }

  if ((month <= 0) || (month > MONTHS_IN_YEAR)) {
    return BAD_DATA;
  }

  if ((day <= 0) || (day > DAYS_IN_MONTH)) {
    return BAD_DATA;
  }

  return OK;
} /* check_date() */

/*
 * Description
 * Checks a VIN to ensure only digits and uppercase letters compose it.
 *
 * Parameters
 * - vin: The VIN to check
 */

int check_vin(char *vin) {
  if (strlen(vin) > MAX_VIN_LEN) {
    return BAD_DATA;
  }

  for (int i = 0; i < strlen(vin); i++) {
    if (isdigit(vin[i])) {
      continue;
    }

    if (isupper(vin[i])) {
      continue;
    }

    return BAD_DATA;
  }

  return OK;
} /* check_vin() */

/*
 * Description
 * Reads line information from a file and stores it into the global variables as
 * tables.
 *
 * Parameters
 * - file_name: The name of the file to input data from
 */

int read_tables(char *file_name) {
  FILE *file = fopen(file_name, "r");
  if (file == NULL) {
    return FILE_READ_ERR;
  }

  g_rental_count = 0;
  while (1) {
    char customer_name[MAX_BUF_LEN] = {};
    char start_date[MAX_BUF_LEN] = {};
    char end_date[MAX_BUF_LEN] = {};
    char vin[MAX_BUF_LEN] = {};
    char make[MAX_BUF_LEN] = {};
    char model[MAX_BUF_LEN] = {};
    float miles = 0.0;
    float rating = 0.0;
    float customer_fee = 0.0;
    float maintenance_cost = 0.0;

    int match = fscanf(file,
        "%49[^|]|%49[^|]|%49[^|]|%49[^,],%49[^,],%49[^|]|%f|%f|%f|%f\n",
        customer_name, start_date, end_date, vin, make, model,
        &miles, &rating, &customer_fee, &maintenance_cost);

    if (match == EOF) {
      break;
    }

    if (match < 10) {
      close_file(file);
      return BAD_DATA;
    }

    if (check_date(start_date) != OK) {
      close_file(file);
      return BAD_DATA;
    }

    if (check_date(end_date) != OK) {
      close_file(file);
      return BAD_DATA;
    }

    if (convert_date(start_date) > convert_date(end_date)) {
      close_file(file);
      return BAD_DATA;
    }

    if (check_vin(vin) != OK) {
      close_file(file);
      return BAD_DATA;
    }

    if (miles < 0) {
      close_file(file);
      return BAD_DATA;
    }

    if ((rating < 0) || (rating > MAX_RATING)) {
      close_file(file);
      return BAD_DATA;
    }

    if (customer_fee <= 0) {
      close_file(file);
      return BAD_DATA;
    }

    if (maintenance_cost < 0) {
      close_file(file);
      return BAD_DATA;
    }

    if (g_rental_count >= MAX_RENTALS) {
      close_file(file);
      return OUT_OF_BOUNDS;
    }

    strncpy(g_rental_history[g_rental_count][0], customer_name, MAX_BUF_LEN);
    strncpy(g_rental_history[g_rental_count][1], start_date, MAX_BUF_LEN);
    strncpy(g_rental_history[g_rental_count][2], end_date, MAX_BUF_LEN);

    strncpy(g_vehicle_info[g_rental_count][0], vin, MAX_BUF_LEN);
    strncpy(g_vehicle_info[g_rental_count][1], make, MAX_BUF_LEN);
    strncpy(g_vehicle_info[g_rental_count][2], model, MAX_BUF_LEN);

    g_rental_stats[g_rental_count][0] = miles;
    g_rental_stats[g_rental_count][1] = rating;
    g_rental_stats[g_rental_count][2] = customer_fee;
    g_rental_stats[g_rental_count][3] = maintenance_cost;

    g_rental_count++;
  }

  close_file(file);

  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  return g_rental_count;
} /* read_tables() */

/*
 * Description
 * Returns the total milage of a specific vehicle by its VIN.
 *
 * Parameters
 * - vin: The VIN of the vehicle to calculate mileage for
 */

float get_total_miles(char *vin) {
  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  if (check_vin(vin) != OK) {
    return BAD_DATA;
  }

  float total_miles = 0.0;
  int lines = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if (strcmp(g_vehicle_info[i][0], vin) != 0) {
      continue;
    }

    total_miles += g_rental_stats[i][0];
    lines++;
  }

  if (lines <= 0) {
    return NOT_FOUND;
  }

  return total_miles;
} /* get_total_miles() */

/*
 * Description
 * Calculates and returns the average customer satisfaction rating for all
 * vehicles of the specified vehicle make,
 *
 * Parameters
 * - make: The make of the vehicle
 */

float avg_brand_satisfaction(char *make) {
  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  float total_rating = 0.0;
  int lines = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if (strcmp(g_vehicle_info[i][1], make) != 0) {
      continue;
    }

    total_rating += g_rental_stats[i][1];
    lines++;
  }

  if (lines <= 0) {
    return NOT_FOUND;
  }

  return total_rating / lines;
} /* avg_brand_satisfaction() */

/*
 * Description
 * Calculates and returns the average maintenance cost for all vehicles of the
 * specified make and model.
 *
 * Parameters
 * - make: The make of the vehicle
 * - model: The model of the vehicle
 */

float avg_maintenance_cost(char *make, char *model) {
  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  float total_cost = 0.0;
  int lines = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if (strcmp(g_vehicle_info[i][1], make) != 0) {
      continue;
    }

    if (strcmp(g_vehicle_info[i][2], model) != 0) {
      continue;
    }

    total_cost += g_rental_stats[i][3];
    lines++;
  }

  if (lines <= 0) {
    return NOT_FOUND;
  }

  return total_cost / lines;
} /* avg_maintenance_cost() */

/*
 * Description
 * Populates the retirable_vehicles array with the VINs of the vehicles that
 * have been driven for total of at least miles miles across all their rentals.
 *
 * Parameters
 * - miles: The total milage required to retire a vehicle
 * - retirable_vehicles: The array of vehicles to be retired
 */

int retire_vehicles(float miles,
                    char retirable_vehicles[MAX_RENTALS][MAX_BUF_LEN]) {
  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  int lines = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if (get_total_miles(g_vehicle_info[i][0]) < miles) {
      continue;
    }

    int previously_recorded = 0;
    for (int j = 0; j < lines; j++) {
      if (strcmp(retirable_vehicles[j], g_vehicle_info[i][0]) == 0) {
        previously_recorded = 1;
        break;
      }
    }

    if (previously_recorded != 0) {
      continue;
    }

    strncpy(retirable_vehicles[lines], g_vehicle_info[i][0], MAX_BUF_LEN);
    lines++;
  }

  return lines;
} /* retire_vehicles() */

/*
 * Description
 * Finds the vehicle make and model with the most number of rentals and returns
 * the index corresponding to the first rental in which it was used.
 */

int popular_make_model() {
  char list_of_unique_make_model[MAX_RENTALS][2][MAX_BUF_LEN] = {};
  int stats_of_unique_make_model[MAX_RENTALS][2] = {};

  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  int lines = 0;
  for (int i = 0; i < g_rental_count; i++) {
    int previously_recorded = 0;
    for (int j = 0; j < lines; j++) {
      if (strcmp(list_of_unique_make_model[j][0],
          g_vehicle_info[i][1]) != 0) {
        continue;
      }

      if (strcmp(list_of_unique_make_model[j][1],
          g_vehicle_info[i][2]) != 0) {
        continue;
      }

      stats_of_unique_make_model[j][1]++;
      previously_recorded = 1;
      break;
    }

    if (previously_recorded != 0) {
      continue;
    }

    strncpy(list_of_unique_make_model[lines][0], g_vehicle_info[i][1],
        MAX_BUF_LEN);
    strncpy(list_of_unique_make_model[lines][1], g_vehicle_info[i][2],
        MAX_BUF_LEN);
    stats_of_unique_make_model[lines][0] = i;
    stats_of_unique_make_model[lines][1] = 1;
    lines++;
  }

  int popular_line = 0;
  int popular_count = 0;

  for (int i = 0; i < lines; i++) {
    if (stats_of_unique_make_model[i][1] > popular_count) {
      popular_line = stats_of_unique_make_model[i][0];
      popular_count = stats_of_unique_make_model[i][1];
    }
  }

  return popular_line;
} /* popular_make_model() */

/*
 * Description
 * Calculates the profitability of a given vehicle. The profitability is
 * calculated as the percentage of the total revenue generated by the vehicle
 * that is profit.
 *
 * Parameters
 * - vin: The VIN of the vehicle to calculate profitability on
 */

float calc_vehicle_profitability(char *vin) {
  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  if (check_vin(vin) != OK) {
    return BAD_DATA;
  }

  float total_cost = 0.0;
  float total_fee = 0.0;
  int lines = 0;
  for (int i = 0; i < g_rental_count; i++) {
    if (strcmp(g_vehicle_info[i][0], vin) != 0) {
      continue;
    }

    total_cost += g_rental_stats[i][3];
    total_fee += g_rental_stats[i][2];
    lines++;
  }

  if (lines <= 0) {
    return NOT_FOUND;
  }

  float profitability = (1 - (total_cost / total_fee)) * 100;

  if (profitability < 0) {
    return 0.0;
  }

  return profitability;
} /* calc_vehicle_profitability() */

/*
 * Description
 * Prints a report of the following layout for a customer:
 *
 * Rental History for <Customer Name>:
 *
 * Rental 1:
 * <Start Date> to <End Date>
 * Vehicle: <Make> <Model> - <VIN>
 * Miles Traveled: <Miles Traveled>
 * Rating: <Rating>
 * Customer Fee: <Customer Fee>
 *
 * Rental 2:
 * <Start Date> to <End Date>
 * Vehicle: <Make> <Model> - <VIN>
 * Miles Traveled: <Miles Traveled>
 * Rating: <Rating>
 * Customer Fee: <Customer Fee>
 * ...
 * Overall Summary:
 * Total Rentals: <Total Rentals>
 * Total Miles Traveled: <Total Miles Traveled>
 * Total Customer Fees: <Total Customer Fees>
 * Most Commonly Rented Vehicle: <Make> <Model>
 *
 * Parameters
 * - out_file: The file to print the report to
 * - customer_name: The customer the report is dedicated to
 */

int generate_customer_report(char *out_file, char *customer_name) {
  if (g_rental_count <= 0) {
    return NO_DATA_POINTS;
  }

  FILE *file = fopen(out_file, "w");
  if (file == NULL) {
    return FILE_WRITE_ERR;
  }

  fprintf(file, "Rental History for %s:\n", customer_name);

  int total_rentals = 0;
  float total_miles = 0.0;
  float total_fees = 0.0;
  int unique_vehicles_used = 0;
  char used_vehicles_list[MAX_RENTALS][2][MAX_BUF_LEN] = {};
  char used_vehicles_amount[MAX_RENTALS] = {};
  for (int i = 0; i < g_rental_count; i++) {
    if (strcmp(g_rental_history[i][0], customer_name) != 0) {
      continue;
    }

    fprintf(file, "\nRental %d:\n", total_rentals + 1);
    fprintf(file, "%s to %s\n", g_rental_history[i][1],
        g_rental_history[i][2]);
    fprintf(file, "Vehicle: %s %s - %s\n", g_vehicle_info[i][1],
        g_vehicle_info[i][2], g_vehicle_info[i][0]);
    fprintf(file, "Miles Traveled: %.2f\n", g_rental_stats[i][0]);
    fprintf(file, "Rating: %.2f\n", g_rental_stats[i][1]);
    fprintf(file, "Customer Fee: %.2f\n", g_rental_stats[i][2]);

    total_rentals++;
    total_miles += g_rental_stats[i][0];
    total_fees += g_rental_stats[i][2];

    int previously_recorded = 0;
    for (int j = 0; j < unique_vehicles_used; j++) {
      if (strcmp(used_vehicles_list[j][0],
          g_vehicle_info[i][1]) != 0) {
        continue;
      }

      if (strcmp(used_vehicles_list[j][1],
          g_vehicle_info[i][2]) != 0) {
        continue;
      }

      used_vehicles_amount[j]++;
      previously_recorded = 1;
      break;
    }

    if (previously_recorded != 0) {
      continue;
    }

    strncpy(used_vehicles_list[unique_vehicles_used][0], g_vehicle_info[i][1],
        MAX_BUF_LEN);
    strncpy(used_vehicles_list[unique_vehicles_used][1], g_vehicle_info[i][2],
        MAX_BUF_LEN);
    used_vehicles_amount[unique_vehicles_used] = 1;
    unique_vehicles_used++;
  }

  char popular_make[MAX_BUF_LEN] = {};
  char popular_model[MAX_BUF_LEN] = {};
  int popular_amount = 0;

  for (int i = 0; i < unique_vehicles_used; i++) {
    if (used_vehicles_amount[i] > popular_amount) {
      strncpy(popular_make, used_vehicles_list[i][0], MAX_BUF_LEN);
      strncpy(popular_model, used_vehicles_list[i][1], MAX_BUF_LEN);
      popular_amount = used_vehicles_amount[i];
    }
  }

  fprintf(file, "\nOverall Summary:\n");
  fprintf(file, "Total Rentals: %d\n", total_rentals);
  fprintf(file, "Total Miles Traveled: %.2f\n", total_miles);
  fprintf(file, "Total Customer Fees: %.2f\n", total_fees);
  fprintf(file, "Most Commonly Rented Vehicle: %s %s",
      popular_make, popular_model);

  close_file(file);
  return OK;
} /* generate_customer_report() */
