/*
 * Homework 2
 * David Wang
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw2.h"

#include <stdio.h>
#include <string.h>

#define MONTHS_IN_YEAR (12)
#define DAYS_IN_MONTH (30)
#define MINUTES_IN_HOUR (60)

/*
 * Description
 * Checks a line for BAD_DATE or BAD_RECORD.
 *
 * Parameters
 * - year: The year of the line
 * - month: The month of the line
 * - day: The day of the line
 * - lab_name: The lab of the line
 * - username: The username of the line
 * - duration: The duration of the line
 * - procs_run: The processes run of the line
 * - top_program: The top program of the line
 * - cpu: The CPU time (hours) of the line
 */

int check_line(int year, int month, int day, char *lab_name,
               char *username, double duration, int procs_run,
               char *top_program, double cpu) {
  if ((year <= 0) || (month <= 0) || (month > MONTHS_IN_YEAR) ||
      (day <= 0) || (day > DAYS_IN_MONTH)) {
    return BAD_DATE;
  }
  if ((duration <= 0.0) || (procs_run <= 0) || (cpu <= 0.0)) {
    return BAD_RECORD;
  }
  return SUCCESS;
} /* check_line() */

/*
 * Description
 * Returns the number of logins (i.e. sessions) the given lab’s computers
 * facilitated on the specified day.
 *
 * Parameters
 * - input_file: The name of the input file
 * - lab: The name of the lab
 * - year: The year of the date
 * - month: The month of the date
 * - day: The day of the date
 */

int count_logins(char *input_file, char *lab, int year, int month, int day) {
  if ((year <= 0) || (month <= 0) || (month > MONTHS_IN_YEAR) ||
      (day <= 0) || (day > DAYS_IN_MONTH)) {
    return BAD_DATE;
  }
  FILE *file = fopen(input_file, "r");
  if (file == NULL) {
    return FILE_READ_ERR;
  }
  int lines = 0;
  int status = SUCCESS;
  while (1) {
    int line_year = 0;
    int line_month = 0;
    int line_day = 0;
    int line_procs_run = 0;
    double line_duration = 0.0;
    double line_cpu = 0.0;
    char line_lab_name[MAX_NAME_SIZE] = {};
    char line_username[MAX_NAME_SIZE] = {};
    char line_top_program[MAX_NAME_SIZE] = {};
    int matches = fscanf(file,
        "%d-%d-%d,\"%29[^\"]\",%29[^,],%lf,%d,\"%29[^\"]\",%lf",
        &line_year, &line_month, &line_day, line_lab_name, line_username,
        &line_duration, &line_procs_run, line_top_program, &line_cpu);
    if (matches == EOF) {
      break;
    }
    if (matches < 9) {
      status = BAD_RECORD;
      break;
    }
    int line_status = check_line(line_year, line_month, line_day,
        line_lab_name, line_username, line_duration, line_procs_run,
        line_top_program, line_cpu);
    if (line_status != SUCCESS) {
      status = line_status;
      break;
    }
    if ((strcmp(line_lab_name, lab) != 0) || (line_year != year) ||
        (line_month != month) || (line_day != day)) {
      continue;
    }
    lines++;
  }
  fclose(file);
  file = NULL;
  if (status != SUCCESS) {
    return status;
  }
  if (lines <= 0) {
    return NO_DATA;
  }
  return lines;
} /* count_logins() */

/*
 * Description
 * Returns the total CPU usage for the given lab within a range of
 * dates.
 *
 * Parameters
 * - input_file: The name of the input file
 * - lab: The name of the lab
 * - start_date: The starting date in the format yyyymmdd
 * - end_date: The ending date in the format yyyymmdd
 */

double total_cpu_usage(char *input_file, char *lab, int start_date,
                       int end_date) {
  int start_day = start_date % 100;
  int start_month = (start_date / 100) % 100;
  int start_year = start_date / 10000;
  int end_day = end_date % 100;
  int end_month = (end_date / 100) % 100;
  int end_year = end_date / 10000;
  if ((start_year <= 0) || (start_month <= 0) ||
      (start_month > MONTHS_IN_YEAR) || (start_day <= 0) ||
      (start_day > DAYS_IN_MONTH) || (end_year <= 0) || (end_month <= 0) ||
      (end_month > MONTHS_IN_YEAR) || (end_day <= 0) ||
      (end_day > DAYS_IN_MONTH)) {
    return BAD_DATE;
  }
  int start_date_in_days = start_year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
      start_month * DAYS_IN_MONTH + start_day;
  int end_date_in_days = end_year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
      end_month * DAYS_IN_MONTH + end_day;
  FILE *file = fopen(input_file, "r");
  if (file == NULL) {
    return FILE_READ_ERR;
  }
  double cpu_hours = 0.0;
  int lines = 0;
  int status = SUCCESS;
  while (1) {
    int line_year = 0;
    int line_month = 0;
    int line_day = 0;
    int line_procs_run = 0;
    double line_duration = 0.0;
    double line_cpu = 0.0;
    char line_lab_name[MAX_NAME_SIZE] = {};
    char line_username[MAX_NAME_SIZE] = {};
    char line_top_program[MAX_NAME_SIZE] = {};
    int matches = fscanf(file,
        "%d-%d-%d,\"%29[^\"]\",%29[^,],%lf,%d,\"%29[^\"]\",%lf",
        &line_year, &line_month, &line_day, line_lab_name, line_username,
        &line_duration, &line_procs_run, line_top_program, &line_cpu);
    if (matches == EOF) {
      break;
    }
    if (matches != 9) {
      status = BAD_RECORD;
      break;
    }
    int line_status = check_line(line_year, line_month, line_day,
        line_lab_name, line_username, line_duration, line_procs_run,
        line_top_program, line_cpu);
    if (line_status != SUCCESS) {
      status = line_status;
      break;
    }
    int line_date_in_days = line_year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
        line_month * DAYS_IN_MONTH + line_day;
    if ((strcmp(line_lab_name, lab) != 0) ||
        (line_date_in_days < start_date_in_days) ||
        (line_date_in_days > end_date_in_days)) {
      continue;
    }
    cpu_hours += (line_cpu / MINUTES_IN_HOUR);
    lines++;
  }
  fclose(file);
  file = NULL;
  if (status != SUCCESS) {
    return status;
  }
  if (lines == 0) {
    return NO_DATA;
  }
  return cpu_hours;
} /* total_cpu_usage() */

/*
 * Description
 * Returns the difference between Vi(m)’s and Emacs’ popularity scores
 * among all lab sessions.
 *
 * Parameters
 * - input_file: The name of the input file
 */

double editor_wars(char *input_file) {
  FILE *file = fopen(input_file, "r");
  if (file == NULL) {
    return FILE_READ_ERR;
  }
  double vi_popularity = 0.0;
  double macs_popularity = 0.0;
  int lines = 0;
  int status = SUCCESS;
  while (1) {
    int line_year = 0;
    int line_month = 0;
    int line_day = 0;
    int line_procs_run = 0;
    double line_duration = 0.0;
    double line_cpu = 0.0;
    char line_lab_name[MAX_NAME_SIZE] = {};
    char line_username[MAX_NAME_SIZE] = {};
    char line_top_program[MAX_NAME_SIZE] = {};
    int matches = fscanf(file,
        "%d-%d-%d,\"%29[^\"]\",%29[^,],%lf,%d,\"%29[^\"]\",%lf",
        &line_year, &line_month, &line_day, line_lab_name, line_username,
        &line_duration, &line_procs_run, line_top_program, &line_cpu);
    if (matches == EOF) {
      break;
    }
    if (matches != 9) {
      status = BAD_RECORD;
      break;
    }
    int line_status = check_line(line_year, line_month, line_day,
        line_lab_name, line_username, line_duration, line_procs_run,
        line_top_program, line_cpu);
    if (line_status != SUCCESS) {
      status = line_status;
      break;
    }
    if (strstr(line_top_program, "vi")) {
      vi_popularity += (line_duration / line_procs_run);
      lines++;
    }
    if (strstr(line_top_program, "macs")) {
      macs_popularity += (line_duration / line_procs_run);
      lines++;
    }
  }
  fclose(file);
  file = NULL;
  if (status != SUCCESS) {
    return status;
  }
  if (lines == 0) {
    return NO_DATA;
  }
  return vi_popularity - macs_popularity;
} /* editor_wars() */

/*
 * Description
 * Returns the line number of the CS 240 student suspected of purposefully
 * overwhelming the lab computers as a way to protest the code standard rules.
 *
 * Parameters
 * - input_file: The name of the input file
 */

int blame_the_kids(char *input_file) {
  FILE *file = fopen(input_file, "r");
  if (file == NULL) {
    return FILE_READ_ERR;
  }
  int current_user_line = 0;
  char current_user_username[MAX_NAME_SIZE] = {};
  double current_user_cpu = 0.0;
  int suspect_user_line = 0;
  double suspect_user_cpu = 0.0;
  int lines = 0;
  int status = SUCCESS;
  while (1) {
    int line_year = 0;
    int line_month = 0;
    int line_day = 0;
    int line_procs_run = 0;
    double line_duration = 0.0;
    double line_cpu = 0.0;
    char line_lab_name[MAX_NAME_SIZE] = {};
    char line_username[MAX_NAME_SIZE] = {};
    char line_top_program[MAX_NAME_SIZE] = {};
    int matches = fscanf(file,
        "%d-%d-%d,\"%29[^\"]\",%29[^,],%lf,%d,\"%29[^\"]\",%lf",
        &line_year, &line_month, &line_day, line_lab_name, line_username,
        &line_duration, &line_procs_run, line_top_program, &line_cpu);
    if (matches == EOF) {
      break;
    }
    if (matches != 9) {
      status = BAD_RECORD;
      break;
    }
    int line_status = check_line(line_year, line_month, line_day,
        line_lab_name, line_username, line_duration, line_procs_run,
        line_top_program, line_cpu);
    if (line_status != SUCCESS) {
      status = line_status;
      break;
    }
    if (strcmp(current_user_username, line_username) == 0) {
      current_user_cpu += line_cpu;
      lines++;
      continue;
    }
    if (current_user_cpu > suspect_user_cpu) {
      suspect_user_line = current_user_line;
      suspect_user_cpu = current_user_cpu;
    }
    current_user_line = lines + 1;
    strcpy(current_user_username, line_username);
    current_user_cpu = line_cpu;
    lines++;
  }
  if (current_user_cpu > suspect_user_cpu) {
    suspect_user_line = current_user_line;
    suspect_user_cpu = current_user_cpu;
  }
  fclose(file);
  file = NULL;
  if (status != SUCCESS) {
    return status;
  }
  if (lines == 0) {
    return NO_DATA;
  }
  return suspect_user_line;
} /* blame_the_kids() */

/*
 * Description
 * Returns the efficiency score of the given lab.
 *
 * Parameters
 * - input_file: The name of the input file
 * - lab: The name of the lab
 */

double efficiency_score(char *input_file, char *lab) {
  FILE *file = fopen(input_file, "r");
  if (file == NULL) {
    return FILE_READ_ERR;
  }
  double total_efficiency = 0.0;
  int lines = 0;
  int status = SUCCESS;
  while (1) {
    int line_year = 0;
    int line_month = 0;
    int line_day = 0;
    int line_procs_run = 0;
    double line_duration = 0.0;
    double line_cpu = 0.0;
    char line_lab_name[MAX_NAME_SIZE] = {};
    char line_username[MAX_NAME_SIZE] = {};
    char line_top_program[MAX_NAME_SIZE] = {};
    int matches = fscanf(file,
        "%d-%d-%d,\"%29[^\"]\",%29[^,],%lf,%d,\"%29[^\"]\",%lf",
        &line_year, &line_month, &line_day, line_lab_name, line_username,
        &line_duration, &line_procs_run, line_top_program, &line_cpu);
    if (matches == EOF) {
      break;
    }
    if (matches != 9) {
      status = BAD_RECORD;
      break;
    }
    int line_status = check_line(line_year, line_month, line_day,
        line_lab_name, line_username, line_duration, line_procs_run,
        line_top_program, line_cpu);
    if (line_status != SUCCESS) {
      status = line_status;
      break;
    }
    if (strcmp(lab, line_lab_name) != 0) {
      continue;
    }
    lines++;
    total_efficiency +=
        (line_duration - line_procs_run * line_procs_run) / line_cpu;
  }
  fclose(file);
  file = NULL;
  if (status != SUCCESS) {
    return status;
  }
  if (lines == 0) {
    return NO_DATA;
  }
  return total_efficiency / lines;

} /* efficiency_score() */

/*
 * Description
 * Prints top_programs of the input file to an output file in the same order.
 *
 * Parameters
 * - input: The input file
 * - output: The output file
 * - lab: The name of the lab
 * - start_date_in_days: The starting date in days since 0001-1-1
 * - end_date_in_days: The ending date in days since 0001-1-1
 */

int print_top_program(FILE *input, FILE *output, char *lab,
                      int start_date_in_days, int end_date_in_days) {
  while (1) {
    int line_year = 0;
    int line_month = 0;
    int line_day = 0;
    char line_lab_name[MAX_NAME_SIZE] = {};
    char line_top_program[MAX_NAME_SIZE] = {};
    int matches = fscanf(input,
        "%d-%d-%d,\"%29[^\"]\",%*29[^,],%*f,%*d,\"%29[^\"]\",%*f",
        &line_year, &line_month, &line_day, line_lab_name, line_top_program);
    if (matches == EOF) {
      break;
    }
    int line_date_in_days = line_year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
        line_month * DAYS_IN_MONTH + line_day;
    if ((strcmp(lab, line_lab_name) != 0) ||
        (line_date_in_days < start_date_in_days) ||
        (line_date_in_days > end_date_in_days)) {
      continue;
    }
    fprintf(output, "%s\n", line_top_program);
  }
  return SUCCESS;
} /* print_top_program() */

/*
 * Description
 * Generates a report containing a summary of the information in the input
 * in the following format.
 * ------------------------------------------------
 * Lab: <lab>
 * Start date: <yyyy>-<mm>-<dd>
 * End date: <yyyy>-<mm>-<dd>
 *
 * Total logins: <logins>
 * Total CPU usage (hours): <cpu-hours>
 * Average CPU usage per login (minutes): <avg-cpu>
 * Processes executed: <processes>
 * Efficiency score: <efficiency>
 *
 * Programs used:
 * <progs>
 * ------------------------------------------------
 *
 * Parameters
 * - input_file: The name of the input file
 * - output_file: The name of the output file
 * - lab: The name of the lab
 * - start_date: The starting date in the format yyyymmdd
 * - end_date: The ending date in the format yyyymmdd
 */

int generate_report(char *input_file, char *output_file, char *lab,
                    int start_date, int end_date) {
  int start_day = start_date % 100;
  int start_month = (start_date / 100) % 100;
  int start_year = start_date / 10000;
  int end_day = end_date % 100;
  int end_month = (end_date / 100) % 100;
  int end_year = end_date / 10000;
  if ((start_year <= 0) || (start_month <= 0) ||
      (start_month > MONTHS_IN_YEAR) || (start_day <= 0) ||
      (start_day > DAYS_IN_MONTH) || (end_year <= 0) || (end_month <= 0) ||
      (end_month > MONTHS_IN_YEAR) || (end_day <= 0) ||
      (end_day > DAYS_IN_MONTH)) {
    return BAD_DATE;
  }
  int start_date_in_days = start_year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
      start_month * DAYS_IN_MONTH + start_day;
  int end_date_in_days = end_year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
      end_month * DAYS_IN_MONTH + end_day;
  FILE *input = fopen(input_file, "r");
  if (input == NULL) {
    return FILE_READ_ERR;
  }
  FILE *output = fopen(output_file, "w");
  if (output == NULL) {
    fclose(input);
    input = NULL;
    return FILE_WRITE_ERR;
  }
  double total_cpu = 0.0;
  int total_processes = 0;
  double total_efficiency = 0.0;
  int lines = 0;
  int status = SUCCESS;
  while (1) {
    int line_year = 0;
    int line_month = 0;
    int line_day = 0;
    int line_procs_run = 0;
    double line_duration = 0.0;
    double line_cpu = 0.0;
    char line_lab_name[MAX_NAME_SIZE] = {};
    char line_username[MAX_NAME_SIZE] = {};
    char line_top_program[MAX_NAME_SIZE] = {};
    int matches = fscanf(input,
        "%d-%d-%d,\"%29[^\"]\",%29[^,],%lf,%d,\"%29[^\"]\",%lf",
        &line_year, &line_month, &line_day, line_lab_name, line_username,
        &line_duration, &line_procs_run, line_top_program, &line_cpu);
    if (matches == EOF) {
      break;
    }
    if (matches != 9) {
      status = BAD_RECORD;
      break;
    }
    int line_status = check_line(line_year, line_month, line_day,
        line_lab_name, line_username, line_duration, line_procs_run,
        line_top_program, line_cpu);
    if (line_status != SUCCESS) {
      status = line_status;
      break;
    }
    int line_date_in_days = line_year * MONTHS_IN_YEAR * DAYS_IN_MONTH +
        line_month * DAYS_IN_MONTH + line_day;
    if ((strcmp(lab, line_lab_name) != 0) ||
        (line_date_in_days < start_date_in_days) ||
        (line_date_in_days > end_date_in_days)) {
      continue;
    }
    lines++;
    total_cpu += line_cpu;
    total_processes += line_procs_run;
    total_efficiency +=
        (line_duration - line_procs_run * line_procs_run) / line_cpu;
  }
  if (status != SUCCESS) {
    fclose(input);
    fclose(output);
    input = NULL;
    output = NULL;
    return status;
  }
  if (lines == 0) {
    fclose(input);
    fclose(output);
    input = NULL;
    output = NULL;
    return NO_DATA;
  }
  fprintf(output, "Lab: %s\n", lab);
  fprintf(output, "Start date: %04d-%02d-%02d\n",
      start_year, start_month, start_day);
  fprintf(output, "End date: %04d-%02d-%02d\n", end_year, end_month, end_day);
  fprintf(output, "\nTotal logins: %d\n", lines);
  fprintf(output, "Total CPU usage (hours): %.2f\n",
      total_cpu / MINUTES_IN_HOUR);
  fprintf(output, "Average CPU usage per login (minutes): %.2f\n",
      total_cpu / lines);
  fprintf(output, "Processes executed: %d\n", total_processes);
  fprintf(output, "Efficiency score: %.2f\n", total_efficiency / lines);
  fprintf(output, "\nPrograms used:\n");
  rewind(input);
  print_top_program(input, output, lab, start_date_in_days, end_date_in_days);
  fclose(input);
  fclose(output);
  input = NULL;
  output = NULL;
  return SUCCESS;
} /* generate_report() */
