/* Modem library member modemdef: the shared modem variables and the command cursor. The order fixes the addresses.
   "unused" marks a variable that no known code uses; its type is inferred from its size and name. */
#ifdef __GNUC__
/* Host build only: the layout needs char bit-fields. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef struct {
    unsigned char reserved : 5;
    unsigned char phase : 3;
} Interrogation;

typedef struct {
    unsigned char ok, max;
} TiesLimit;

unsigned char Sregisters[80];
unsigned long at_command_timer;
unsigned long S18_timer;
unsigned char at_com_result;
unsigned char last_s_used;
unsigned char *ptr_num_buff; /* unused */
unsigned char fixed_dte_speed;
unsigned char fixed_dte_format;
unsigned char line_length;
unsigned char CMD_BUF[129];
unsigned short CMD_B_PT;
unsigned char S3_THEN;
unsigned char S4_MASK;
unsigned char Z_COMMAND;
unsigned char SS22;
unsigned char SS41;
unsigned char s27_copy;
unsigned char s31_copy;
Interrogation interrogation;
unsigned char *ptr_dial_string; /* unused */
unsigned char *ptr_logon_buff; /* unused */
unsigned char log_buf[45];
unsigned char dial_buf[35];
unsigned char log_size;
unsigned char logon_to_use;
unsigned long logon_timer; /* unused */
unsigned char logon_phase;
unsigned char logon_cmd; /* unused */
unsigned char pause_started; /* unused */
unsigned char test_phase;
unsigned char anl_phase;
unsigned char rdl_phase;
unsigned char end_test_phase;
unsigned short error_cnt;
unsigned long test_timer;
unsigned char line_monitor_phase;
unsigned char mon_ret_phase;
unsigned char ret_cntr;
unsigned char v32_v34_ret_cntr;
unsigned char fb_cntr;
unsigned char ffwd_on;
unsigned char ffwd_suspended;
unsigned char o1_cmd_retrain;
unsigned char remote_init_ret;
unsigned char present_rx_rate;
unsigned char wish_rx_rate;
unsigned char initial_rx_rate;
unsigned long present_modulation;
unsigned long line_monitor_timer;
unsigned long carrier_lost_timer;
unsigned long mse_pace_timer;
unsigned long mse_good_timer;
unsigned long v32_v34_fbw_timer;
unsigned long v32_v34_retw_timer;
unsigned long line_estab_timer;
unsigned long auto_fax_timer; /* unused */
unsigned long timer_1300hz;
unsigned long timer_2100hz;
unsigned long timer_2225_2250hz;
unsigned long cng_timer; /* unused */
unsigned char dp_max_rate;
unsigned long dp_mod_types;
unsigned char no_connection_yet;
unsigned char max_connection_tx_speed;
unsigned char max_connection_rx_speed;
unsigned char last_connection_tx_speed;
unsigned char last_connection_rx_speed;
unsigned char line_estab_phase;
unsigned char speed_of_dce;
unsigned long ct_timer;
unsigned char calling_tone_on;
unsigned char previous_filter_state;
unsigned char busy_cntr;
unsigned long busy_rb_timer;
unsigned long rts_to_cts_timer; /* unused */
unsigned long dtr_timer;
unsigned long ring_timer;
unsigned long lease_line_timer;
unsigned char maintain_phase;
unsigned char ring_monitor_phase;
unsigned char v24_anl_previous;
unsigned char v24_rdl_previous;
unsigned char cts_is_low; /* unused */
unsigned long OFF_HOOK_TIM;
unsigned long WAIT_TIM;
unsigned long ON_LI_TIM;
char carrier_off;
unsigned long IdTimer; /* unused */
unsigned long CMD_ECHO_TIM;
unsigned long dcd_timer;
unsigned char speed_of_AT;
unsigned char format_of_AT;
unsigned char prsc_100;
unsigned long TIM_208US;
unsigned char timer_at_4k8;
unsigned long BL_clock_parse_tmr;
unsigned char ties_cmd_buff[41];
unsigned char ties_cmd_ptr;
unsigned char ties_phase;
unsigned char ties_s_reg;
unsigned char ties_upper_range;
const TiesLimit *ties_cmd_tbl_ptr;
unsigned long dial_timer;
unsigned long dial_timer2;
unsigned long last_digit_timer;
unsigned char *dial_string_ptr;
unsigned char dial_phase;
unsigned char dial_exec_phase;
unsigned char lcs_previous_state; /* unused */
unsigned char dial_buffer[72];
unsigned char mute_is_on;
unsigned char NoSilenceFor210ms;
unsigned long dt_timer;
unsigned long wfdt_timer;
unsigned long dt_valid_tim;
unsigned char v25_bis_com_result; /* unused */
unsigned char PwrUpWithSpeed;

unsigned char *ptr_CMD_ALT = CMD_BUF;
