#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include "savestate.h"
#include "scenario.h"


#define PATH_LEN 128	        // max dlugosc sciezki
#define PATH_FORMAT "%127s"     // limit w sscanf = PATH_LEN - 1
#define MAX_LABEL_LEN 16        // max dlugosc naglowka akcji
#define ERR_LEN 37              // dlugosc bledu
#define SYMSTATE_VERSION 1      // wersja do sprawdzania pliku



static int read_next_line(FILE* f, char* line, int line_size, int* line_no, char* err, int err_size) {
    (*line_no)++;

    if (fgets(line, line_size, f) == NULL) {
        snprintf(err, err_size, "brakuje linii %d", *line_no);
        return 0;
    }
    return 1;
}

int savestate_save(const Simulation* sim, const char* path, char* err, int err_size) {
    int phase = 0; // 0=NS, 1=EW
    FILE* stateFile;
    stateFile = fopen(path, "w");
    const Intersection* x = &sim->intersection;
    int i, j, k;

    if (stateFile == NULL) {
        snprintf(err, err_size, "blad przy tworzeniu zapisu '%s'", path);
        return 0;
    }

    if (x->current_phase == PHASE_EW) {
        phase = 1;
    }

    fprintf(stateFile, "SYMSTATE %d\n", SYMSTATE_VERSION);
    fprintf(stateFile, "NUM_LANES %d %d %d %d\n", x->roads[DIR_NORTH].lane_count, x->roads[DIR_EAST].lane_count,
        x->roads[DIR_SOUTH].lane_count,  x->roads[DIR_WEST].lane_count);
    fprintf(stateFile, "GREEN %d\n", x->green_time);
    fprintf(stateFile, "PHASE %d\n", phase);
    fprintf(stateFile, "P_TIMER %d\n", x->phase_timer);
    fprintf(stateFile, "MAX_STEP %d\n", sim->config.total_steps);
    fprintf(stateFile, "STEP %d\n", sim->current_step);
    fprintf(stateFile, "NEXT_V %d\n", sim->next_vehicle_id);
    
    fprintf(stateFile, "LANES\n");
    for (i = 0; i < DIR_COUNT; i++)
    {
        const Road* r = &x->roads[i];
        for (j = 0; j < r->lane_count; j++)
        {
            fprintf(stateFile, "%s %d %d %d %d %ld\n", 
                direction_name(r->direction), 
                j, 
                r->lanes[j].max_queue_len, 
                r->lanes[j].served, 
                r->lanes[j].rejected, 
                r->lanes[j].total_wait);
        }
    }
    fprintf(stateFile, "ENDL\n");

    fprintf(stateFile, "CARS\n");
    for (i = 0; i < DIR_COUNT; i++)
    {
        const Road* r = &x->roads[i];
        for (j = 0; j < r->lane_count; j++)
        {
            for (k = 0; k < queue_size(&r->lanes[j].queue); k++)
            {
                const Vehicle* v = queue_get(&r->lanes[j].queue, k);

                fprintf(stateFile, "%s %d %d %d\n", direction_name(r->direction), j, v->id, v->arrival_step);
            }
        }
    }
    fprintf(stateFile, "ENDC\n");

    if (fclose(stateFile) == EOF) {
        snprintf(err, err_size, "blad przy zapisie pliku '%s'", path);
        return 0;
    }

    return 1;
}

int savestate_load(Simulation* sim, Config* cfg, const char* path, char* err, int err_size) {
    Simulation fresh;
    Config tmpcfg;
    FILE* loadFile;
    char line[MAX_LINE_LEN];
    char label[MAX_LABEL_LEN];
    int version, green_t, phase, p_time, step, max_step, next_v; //phase 0=NS, 1=EW
    char extra;
    int line_no = 0;
    int n[DIR_COUNT];

    loadFile = fopen(path, "r");
    if (loadFile == NULL) {
        snprintf(err, err_size, "blad przy otwieraniu %s", path);
        return 0;
    }

    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }

    if (sscanf(line, "%15s %d %c", label, &version, &extra) != 2 || strcmp(label, "SYMSTATE") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano SYMSTATE 1", line_no);
        fclose(loadFile);
        return 0;
    }

    if (version != SYMSTATE_VERSION) {
        snprintf(err, err_size, "blad wersji (jest %d, oczekiwano %d)", version, SYMSTATE_VERSION);
        fclose(loadFile);
        return 0;
    }


    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }

    if (sscanf(line, "%15s %d %d %d %d %c",label, &n[DIR_NORTH], &n[DIR_EAST], &n[DIR_SOUTH], &n[DIR_WEST], &extra) != 5 || strcmp(label, "NUM_LANES") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano NUM_LANES x x x x", line_no);
        fclose(loadFile);
        return 0;
    }
    if (!config_set_lanes(&tmpcfg, n)) {
        snprintf(err, err_size, "linia %d: blad ilosci lane", line_no);
        fclose(loadFile);
        return 0;
    }



    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }

    if (sscanf(line, "%15s %d %c", label, &green_t, &extra) != 2 || strcmp(label, "GREEN") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano GREEN t", line_no);
        fclose(loadFile);
        return 0;
    }
    if (!config_set_green(&tmpcfg, green_t)) {
        snprintf(err, err_size, "linia %d: blad czasu green", line_no);
        fclose(loadFile);
        return 0;
    }



    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }
    if (sscanf(line, "%15s %d %c", label, &phase, &extra) != 2 || strcmp(label, "PHASE") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano PHASE 0/1", line_no);
        fclose(loadFile);
        return 0;
    }
    if (phase<0 || phase >= PHASE_COUNT) {
        snprintf(err, err_size, "linia %d: zla wartosc phase(0/1)", line_no);
        fclose(loadFile);
        return 0;
    }


    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }
    if (sscanf(line, "%15s %d %c", label, &p_time, &extra) != 2 || strcmp(label, "P_TIMER") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano P_TIMER t", line_no);
        fclose(loadFile);
        return 0;
    }
    if (p_time < 0 || p_time >= green_t) {
        snprintf(err, err_size, "linia %d: zla wartosc P_TIMER t", line_no);
        fclose(loadFile);
        return 0;
    }


    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }
    if (sscanf(line, "%15s %d %c", label, &max_step, &extra) != 2 || strcmp(label, "MAX_STEP") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano MAX_STEP s", line_no);
        fclose(loadFile);
        return 0;
    }
    if (max_step < 0 ) {
        snprintf(err, err_size, "linia %d: zla wartosc MAX_STEP s", line_no);
        fclose(loadFile);
        return 0;
    }



    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }
    if (sscanf(line, "%15s %d %c", label, &step, &extra) != 2 || strcmp(label, "STEP") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano STEP s", line_no);
        fclose(loadFile);
        return 0;
    }
    if (max_step == NO_STEP_LIMIT) {
        if (step < 0) {
            snprintf(err, err_size, "linia %d: zla wartosc STEP s", line_no);
            fclose(loadFile);
            return 0;
        }
    }
    else  if(step > max_step || step<0) {
        snprintf(err, err_size, "linia %d: zla wartosc STEP s", line_no);
        fclose(loadFile);
        return 0;
    }


    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }
    if (sscanf(line, "%15s %d %c", label, &next_v, &extra) != 2 || strcmp(label, "NEXT_V") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano NEXT_V id", line_no);
        fclose(loadFile);
        return 0;
    }
    if (next_v < 0) {
        snprintf(err, err_size, "linia %d: zla wartosc NEXT_V id", line_no);
        fclose(loadFile);
        return 0;
    }


    tmpcfg.total_steps = max_step;
    if (!sim_init(&fresh, &tmpcfg)) {
        snprintf(err, err_size, "blad przy inicjalizacji");
        fclose(loadFile);
        return 0;
    }
    fresh.intersection.current_phase = (Phase)phase;
    fresh.intersection.phase_timer = p_time;
    fresh.current_step = step;
    fresh.next_vehicle_id = next_v;
    
    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }
    if (sscanf(line, "%15s %c", label, &extra) != 1 || strcmp(label, "LANES") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano LANES", line_no);
        fclose(loadFile);
        return 0;
    }

    Direction dir;
    char dir_char;
    int lane, max_len, served, rejected;
    long int total_wait;

    while (1) {
        if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
            fclose(loadFile);
            return 0;
        }
        if (sscanf(line, "%15s %c", label, &extra) == 1 && strcmp(label, "ENDL") == 0) {
            break;
        }

        if (sscanf(line, " %c %d %d %d %d %ld %c", &dir_char, &lane, &max_len, &served, &rejected, &total_wait, &extra) != 6) {
            snprintf(err, err_size, "linia %d: zle dane lane`ow", line_no);
            fclose(loadFile);
            return 0;
        }

        if (!parse_direction(dir_char, &dir)) {
            snprintf(err, err_size, "linia %d:  bledny dir", line_no);
            fclose(loadFile);
            return 0;
        }

        if ( served < 0 || rejected < 0 || total_wait < 0 || lane<0 || (lane > fresh.intersection.roads[dir].lane_count - 1) 
            || max_len < 0 || max_len>MAX_QUEUE_LEN) {

            snprintf(err, err_size, "linia %d: bledne wartosci lane`ow", line_no);
            fclose(loadFile);
            return 0;
        }
        fresh.intersection.roads[dir].lanes[lane].max_queue_len = max_len;
        fresh.intersection.roads[dir].lanes[lane].rejected = rejected;
        fresh.intersection.roads[dir].lanes[lane].served = served;
        fresh.intersection.roads[dir].lanes[lane].total_wait = total_wait;
    }

    if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
        fclose(loadFile);
        return 0;
    }
    if (sscanf(line, "%15s %c", label, &extra) != 1 || strcmp(label, "CARS") != 0) {
        snprintf(err, err_size, "linia %d: oczekiwano CARS", line_no);
        fclose(loadFile);
        return 0;
    }


    Vehicle v;
    int id, arrival;


    while (1) {
        if (!read_next_line(loadFile, line, sizeof(line), &line_no, err, err_size)) {
            fclose(loadFile);
            return 0;
        }
        if (sscanf(line, "%15s %c", label, &extra) == 1 && strcmp(label, "ENDC") == 0) {
            break;
        }

        if (sscanf(line, " %c %d %d %d %c", &dir_char, &lane, &id, &arrival, &extra) != 4) {
            snprintf(err, err_size, "linia %d: zle dane aut", line_no);
            fclose(loadFile);
            return 0;
        }
        if (!parse_direction(dir_char, &dir)) {
            snprintf(err, err_size, "linia %d: bledny dir auta", line_no);
            fclose(loadFile);
            return 0;
        }
        if (lane < 0 || (lane > fresh.intersection.roads[dir].lane_count - 1) || id < 0 || arrival<0 || arrival > fresh.current_step) {
            snprintf(err, err_size, "linia %d: zle dane aut", line_no);
            fclose(loadFile);
            return 0;
        }

        v.arrival_step = arrival;
        v.id = id;
        if (!queue_push(&fresh.intersection.roads[dir].lanes[lane].queue, v)) {
            snprintf(err, err_size, "linia %d: kolejka pelna", line_no);
            fclose(loadFile);
            return 0;
        }
    }
    fclose(loadFile);
    *sim = fresh;
    *cfg = tmpcfg;
    return 1;

}