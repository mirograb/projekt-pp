#define _CRT_SECURE_NO_WARNINGS
#include "savestate.h"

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

    fprintf(stateFile, "SYMSTATE 1\n");
    fprintf(stateFile, "NUM_LANES %d %d %d %d\n", x->roads[DIR_NORTH].lane_count, x->roads[DIR_EAST].lane_count,
        x->roads[DIR_SOUTH].lane_count,  x->roads[DIR_WEST].lane_count);
    fprintf(stateFile, "GREEN %d\n", x->green_time);
    fprintf(stateFile, "PHASE %d\n", phase);
    fprintf(stateFile, "P_TIMER %d\n", x->phase_timer);
    fprintf(stateFile, "STEP %d\n", sim->current_step);
    fprintf(stateFile, "MAX_STEP %d\n", sim->config.total_steps);
    fprintf(stateFile, "NEXT_V %d\n", sim->next_vehicle_id);
    
    fprintf(stateFile, "LANES\n");
    for (i = 0; i < DIR_COUNT; i++)
    {
        const Road* r = &x->roads[i];
        for (j = 0; j < r->lane_count; j++)
        {
            fprintf(stateFile, "%s %d %d %d %d %ld\n", direction_name(r->direction), j, r->lanes[j].max_queue_len, r->lanes[j].served, r->lanes[j].rejected, r->lanes[j].total_wait);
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