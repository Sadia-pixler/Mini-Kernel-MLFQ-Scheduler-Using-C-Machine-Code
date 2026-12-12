#include <stddef.h>
#include "scheduler.h"
#include "process.h"
#include "io.h"

int current_pid = -1;
queue_t mlfq[MAX_QUEUES];

static int tick = 0;

/* Layout */
static int header_row = 7;
static int table_row_start = 9;
static int table_max_rows = 16; // 0..15 ticks

/* ---------------- Helpers ---------------- */
static void int_to_str(int val,char *buf){
    if (val == 0) { buf[0] = '0'; buf[1] = '\0'; return; }
    char tmp[10]; int i = 0;
    while (val) { tmp[i++] = '0' + (val % 10); val /= 10; }
    int j = 0; while (i--) buf[j++] = tmp[i]; buf[j] = '\0';
}

static void str_append(char *dest,const char *src){
    while(*dest) dest++;
    while(*src) *dest++ = *src++;
    *dest = '\0';
}

static void build_action(char *buf, process_t *p, const char *status){
    buf[0] = '\0';
    str_append(buf,"P");
    char tmp[4]; int_to_str(p->pid,tmp); str_append(buf,tmp);
    str_append(buf," ");
    str_append(buf,status);
    str_append(buf," -> ");
    const char *names[3] = {"High","Medium","Low"};
    str_append(buf,names[p->queue_level]);
}

/* ---------------- Queue helpers ---------------- */
static int queue_time_slice(int q) {
    if(q==0) return TIME_SLICE_HIGH;
    if(q==1) return TIME_SLICE_MEDIUM;
    return TIME_SLICE_LOW;
}

static process_t* pick_next_process(int *out_q,int *out_idx){
    for(int q=0;q<MAX_QUEUES;q++){
        for(int i=0;i<mlfq[q].count;i++){
            if(mlfq[q].procs[i]->state==PROC_READY){
                *out_q=q; *out_idx=i;
                return mlfq[q].procs[i];
            }
        }
    }
    return NULL;
}

static void remove_from_queue(int q,int index){
    for(int i=index;i<mlfq[q].count-1;i++)
        mlfq[q].procs[i]=mlfq[q].procs[i+1];
    mlfq[q].count--;
}

void scheduler_add_process(process_t *p){
    int q=p->queue_level;
    mlfq[q].procs[mlfq[q].count++]=p;
}

/* ---------------- Header ---------------- */
void scheduler_print_header(void){
    for(int r=header_row;r<=header_row+1;r++)
        for(int c=0;c<VGA_WIDTH;c++) put_char_at(' ',r,c);

    print_at_col("Tick|Running| High       |   Medium     |  Low       |  Action", header_row, 0);
    print_at_col("----------------------------------------------------------------------", header_row+1, 0);
}

/* ---------------- Print Tick ---------------- */
static void print_tick_num(int t,int row,int col){
    if(t<10) put_char_at('0'+t,row,col);
    else{
        put_char_at('0'+(t/10),row,col);
        put_char_at('0'+(t%10),row,col+1);
    }
}

/* ---------------- Scheduler tick ---------------- */
int scheduler_tick(void){
    int active=0;
    for(int q=0;q<MAX_QUEUES;q++)
        for(int i=0;i<mlfq[q].count;i++)
            if(mlfq[q].procs[i]->state!=PROC_DONE)
                active=1;

    if(!active){
        int row = table_row_start + table_max_rows;
        for(int c=0;c<VGA_WIDTH;c++) put_char_at(' ',row,c);
        print_at_col("[Kernel] All processes completed.", row, 0);
        return -1;
    }

    int q, idx;
    process_t *p = pick_next_process(&q,&idx);
    if(!p) return -1;

    current_pid = p->pid;
    char action[32];

    // Table row
    int row = table_row_start + tick;
    if(row >= table_row_start + table_max_rows) row = table_row_start + table_max_rows-1;

    for(int c=0;c<VGA_WIDTH;c++) put_char_at(' ',row,c);

    print_tick_num(tick,row,0);
    put_char_at('P',row,6);
    put_char_at('0'+p->pid,row,7);

    int cols[3]={12,27,42};
    for(int i=0;i<MAX_QUEUES;i++){
        int col=cols[i];
        for(int j=0;j<mlfq[i].count;j++){
            put_char_at('P',row,col);
            put_char_at('0'+mlfq[i].procs[j]->pid,row,col+1);
            col+=3;
        }
    }

    // Run tick
    p->state=PROC_RUNNING;
    p->time_slice--;
    p->total_runtime--;

    // Determine action
    if(p->total_runtime<=0){
        p->state=PROC_DONE;
        action[0]='\0';
        str_append(action,"P");
        char tmp[4]; int_to_str(p->pid,tmp); str_append(action,tmp);
        str_append(action," completed");
    }
    else if(p->time_slice<=0){
        if(p->queue_level<MAX_QUEUES-1) p->queue_level++;
        p->time_slice=queue_time_slice(p->queue_level);
        build_action(action,p,"demoted");
    }
    else if(p->queue_level==MAX_QUEUES-1 && p->time_slice>0){
        if(p->queue_level>0) p->queue_level--;
        build_action(action,p,"promoted");
    }
    else{
        build_action(action,p,"stays");
    }

    remove_from_queue(q,idx);
    if(p->state!=PROC_DONE){
        p->state=PROC_READY;
        scheduler_add_process(p);
    }

    print_at_col(action,row,55);

    tick++;
    return p->pid;
}

