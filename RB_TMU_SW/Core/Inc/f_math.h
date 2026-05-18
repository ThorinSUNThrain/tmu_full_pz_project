/*
 * f_math.h
 *
 *  Created on: Nov 10, 2025
 *      Author: Yaroslav
 */

#ifndef INC_F_MATH_H_
#define INC_F_MATH_H_

#define F_MATH_ACCURACY 1e-7

#ifdef PI
#undef PI
#endif
#ifdef HALF_PI
#undef HALF_PI
#endif

#define PI 3.14159265358979323846f
#define HALF_PI 1.57079632679489661923f

#define RAD_TO_DEG(a) ((a)*180.0 / PI)
#define DEG_TO_RAD(a) ((a)*PI / 180.0)

#define F_MATH_ACCURACY_SCALED 2LL       // Non FPU mathematic accuracy scale factor
#define ANGLE_SCALE            1000000LL // Non FPU mathematic angle scale factor
#define INT_SCALE              1000000LL // Non FPU mathematic integer scale factor
#define RAD_TO_DEG_SCALED(a)   (((int64_t)(a) * (uint32_t)(180.0 * ANGLE_SCALE / PI)) / ANGLE_SCALE)
#define DEG_TO_RAD_SCALED(a)   (((int64_t)(a) * (uint32_t)(PI * ANGLE_SCALE / 180.0)) / ANGLE_SCALE)
#define PI_SCALED              ((uint32_t)(PI * ANGLE_SCALE))
#define HALF_PI_SCALED         ((uint32_t)(HALF_PI * ANGLE_SCALE))
#define F32_TO_Q31(x)          ((int32_t)((x)*0x7fffffff))
#define F32_TO_Q15(x)          ((int16_t)((x)*0x7fff))
#define Q31_TO_F32(x)          (float((x) / 0x7fffffff))
#define Q15_TO_F32(x)          (float((x) / 0x7fff))

/* ====================================================================== */
/*                             Data types                                 */
/* ====================================================================== */
typedef struct {
    uint16_t nmax; /* Maximum number of elements */
    uint16_t n;    /* Current number of elements */
    int16_t  mean; /* Exponential mean           */
} ema_filter_q15_t;

typedef struct {
    uint16_t nmax; /* Maximum number of elements  */
    uint16_t n;    /* Current number of elements  */
    int32_t mean;  /* Exponential mean           */
} ema_filter_q31_t;

typedef struct {
    uint16_t nmax; /* Maximum number of elements */
    uint16_t n;    /* Current number of elements */
    float    mean; /* Exponential mean           */
} ema_filter_f32_t;

typedef struct {
    int16_t *buf; /* Buffer array         */
    uint16_t win; /* Buffer size (window) */
    uint16_t idx; /* Current index        */
    int32_t sum;  /* Running sum          */
} ma_filter_q15_t;

typedef struct {
    int32_t *buf; /* Buffer array         */
    uint16_t win; /* Buffer size (window) */
    uint16_t idx; /* Current index        */
    int64_t sum;  /* Running sum          */
} ma_filter_q31_t;

typedef struct {
    float *buf;   /* Buffer array         */
    uint16_t win; /* Buffer size (window) */
    uint16_t idx; /* Current index        */
    float sum;    /* Running sum          */
} ma_filter_f32_t;

typedef struct {
    int32_t data[3]; /* Data buffer    */
    uint8_t cnt;     /* Sample counter */
} median_filter_q31_t;

typedef struct {
    int16_t data[3]; /* Data buffer    */
    uint8_t cnt;     /* Sample counter */
} median_filter_q15_t;

typedef struct {
    float data[3]; /* Data buffer    */
    uint8_t cnt;   /* Sample counter */
} median_filter_f32_t;

typedef struct {
    int32_t *buf; /* Data buffer                    */
    uint16_t pnt; /* Number of points (buffer size) */
    uint16_t idx; /* Current index                  */
    uint32_t ts;  /* Time step (ms)                 */
    int64_t sum;  /* Running sum                    */
} cyclic_square_q31_t;

typedef struct {
    int16_t *buf; /* Data buffer                    */
    uint16_t pnt; /* Number of points (buffer size) */
    uint16_t idx; /* Current index                  */
    uint32_t ts;  /* Time step (ms)                 */
    int32_t sum;  /* Running sum                    */
} cyclic_square_q15_t;

typedef struct {
    float *buf;   /* Data buffer                    */
    uint16_t pnt; /* Number of points (buffer size) */
    uint16_t idx; /* Current index                  */
    uint32_t ts;  /* Time step (ms)                 */
    float sum;    /* Running sum                    */
} cyclic_square_f32_t;

typedef struct {
    float *history;
    float *coeffs;
    uint16_t taps;
    uint16_t idx;
} fir_f32_t;

typedef struct {
    int16_t *history;
    int16_t *coeffs;
    uint16_t taps;
    uint16_t idx;
} fir_q15_t;

typedef struct {
    int32_t *history;
    int32_t *coeffs;
    uint16_t taps;
    uint16_t idx;
} fir_q31_t;

/* Complementary HPF filter */
typedef struct {
    float beta; /* Complementary filter coefficient */
    float lpf;  /* Low-pass filter output           */
} compl_hpf_f32_t;

typedef struct {
    int16_t beta; /* Complementary filter coefficient */
    int32_t lpf;  /* Low-pass filter output           */
} compl_hpf_q15_t;

typedef struct {
    int32_t beta; /* Complementary filter coefficient */
    int64_t lpf;   /* Low-pass filter output           */
} compl_hpf_q31_t;

/* Gated Complementary HPF filter with window */
typedef struct {
    float max;     /* Maximum sample seen in current window                  */
    float min;     /* Minimum sample seen in current window                  */
    float mean;    /* Current estimate of the baseline (DC) component        */
    float accum;   /* Sum of all samples in the window                       */
    float thr;     /* Threshold on (max–min) to decide if window is "stable" */
    uint32_t smps; /* Number of samples processed in current window          */
    uint32_t win;  /* Window length before updating baseline                 */
} win_compl_hpf_f32_t;

typedef struct {
    int32_t max;   /* Maximum sample seen in current window                  */
    int32_t min;   /* Minimum sample seen in current window                  */
    int32_t mean;  /* Current estimate of the baseline (DC) component        */
    int64_t accum; /* Sum of all samples in the window                       */
    int32_t thr;   /* Threshold on (max–min) to decide if window is "stable" */
    uint32_t smps; /* Number of samples processed in current window          */
    uint32_t win;  /* Window length before updating baseline                 */
} win_compl_hpf_q31_t;

typedef struct {
    int16_t max;   /* Maximum sample seen in current window                  */
    int16_t min;   /* Minimum sample seen in current window                  */
    int16_t mean;  /* Current estimate of the baseline (DC) component        */
    int32_t accum; /* Sum of all samples in the window                       */
    int16_t thr;   /* Threshold on (max–min) to decide if window is "stable" */
    uint32_t smps; /* Number of samples processed in current window          */
    uint32_t win;  /* Window length before updating baseline                 */
} win_compl_hpf_q15_t;

/* Gated Complementary HPF filter */
#define SMP_TO_STABILIZE(beta) ((uint32_t)(5.0f / beta))
typedef struct {
    float beta;             /* Complementary filter coefficient       */
    float stable_lpf;       /* Stabled Low-pass filter output         */
    float live_lpf;         /* Actual Low-pass filter output          */
    float thr;              /* The threshold for the gating mechanism */
    uint32_t smp_processed; /* Samples processed                      */
    uint32_t smp2init;      /* Samples to get filter initialized      */
    uint32_t smp2stabilize; /* Samples to get filter stabilized       */
} gated_compl_hpf_f32_t;

typedef struct {
    uint8_t beta;           /* Complementary filter coefficient       */
    int32_t stable_lpf;     /* Stabled Low-pass filter output         */
    int32_t live_lpf;       /* Actual Low-pass filter output          */
    int32_t thr;            /* The threshold for the gating mechanism */
    uint32_t smp_processed; /* Samples processed                      */
    uint32_t smp2init;      /* Samples to get filter initialized      */
    uint32_t smp2stabilize; /* Samples to get filter stabilized       */
} gated_compl_hpf_q15_t;

typedef struct {
    uint16_t beta;          /* Complementary filter coefficient       */
    int64_t stable_lpf;     /* Stabled Low-pass filter output         */
    int64_t live_lpf;       /* Actual Low-pass filter output          */
    int32_t thr;            /* The threshold for the gating mechanism */
    uint32_t smp_processed; /* Samples processed                      */
    uint32_t smp2init;      /* Samples to get filter initialized      */
    uint32_t smp2stabilize; /* Samples to get filter stabilized       */
} gated_compl_hpf_q31_t;

/**
 * @brief Constructor of Smart Complementary HPF with pulse freeze & fast recovery
 * @param beta_            Complementary filter coefficient
 * @param thr_             The threshold for the gating mechanism
 * @param smp2init_       Samples to get filter initialized
 * @param smp2reset_      Samples to reset filter
 * @param smp2recovery_   Samples to recovery filter
 * @note  State machine status (stm):
 *      0 -> RECOVERY & INIT
 *      1 -> PULSE
 *      2 -> QUIET
 **/
#define SMT_COMPL_HPF_CONSTRUCTOR(beta_, thr_, smp2init_, smp2reset_, smp2recovery_)     \
    {                                                                                    \
        .beta = beta_,                      /* Complementary filter coefficient       */ \
            .stable_lpf    = 0,             /* Stabled Low-pass filter output         */ \
            .live_lpf      = 0,             /* Actual Low-pass filter output          */ \
            .thr           = thr_,          /* The threshold for the gating mechanism */ \
            .prev_inp      = 0,             /* Previous input sample                  */ \
            .smp_processed = 0,             /* Samples processed                      */ \
            .smp2init      = smp2init_,     /* Samples to get filter initialized      */ \
            .smp2reset     = smp2reset_,    /* Samples to reset filter                */ \
            .smp2recovery  = smp2recovery_, /* Samples to recovery filter             */ \
            .smp2reset_cnt = 0,             /* Samples to reset filter counter        */ \
            .stm = 0                        /* State machine status: INIT             */ \
    }

/*  Smart Complementary HPF with pulse freeze & fast recovery */
typedef struct {
    float beta;             /* Complementary filter coefficient       */
    float stable_lpf;       /* Stabled Low-pass filter output         */
    float live_lpf;         /* Actual Low-pass filter output          */
    float thr;              /* The threshold for the gating mechanism */
    float prev_inp;         /* Previous input sample                  */
    uint32_t smp_processed; /* Samples processed                      */
    uint32_t smp2init;      /* Samples to get filter initialized      */
    uint32_t smp2reset;     /* Samples to reset filter                */
    uint32_t smp2recovery;  /* Samples to recovery filter             */
    uint32_t smp2reset_cnt; /* Samples to reset filter counter        */
    uint16_t stm;           /* State machine status:
                             *   0 -> RECOVERY & INIT
                             *   1 -> PULSE
                             *   2 -> QUIET                           */
} smt_compl_hpf_f32_t;

typedef struct {
    int16_t beta;           /* Complementary filter coefficient       */
    int32_t stable_lpf;     /* Stabled Low-pass filter output         */
    int32_t live_lpf;       /* Actual Low-pass filter output          */
    int16_t thr;            /* The threshold for the gating mechanism */
    int16_t prev_inp;       /* Previous input sample                  */
    uint32_t smp_processed; /* Samples processed                      */
    uint32_t smp2init;      /* Samples to get filter initialized      */
    uint32_t smp2reset;     /* Samples to reset filter                */
    uint32_t smp2recovery;  /* Samples to recovery filter             */
    uint32_t smp2reset_cnt; /* Samples to reset filter counter        */
    uint16_t stm;           /* State machine status:
                             *   0 -> RECOVERY & INIT
                             *   1 -> PULSE
                             *   2 -> QUIET                           */
} smt_compl_hpf_q15_t;

typedef struct {
    int32_t beta;           /* Complementary filter coefficient       */
    int64_t stable_lpf;     /* Stabled Low-pass filter output         */
    int64_t live_lpf;       /* Actual Low-pass filter output          */
    int32_t thr;            /* The threshold for the gating mechanism */
    int32_t prev_inp;       /* Previous input sample                  */
    uint32_t smp_processed; /* Samples processed                      */
    uint32_t smp2init;      /* Samples to get filter initialized      */
    uint32_t smp2reset;     /* Samples to reset filter                */
    uint32_t smp2recovery;  /* Samples to recovery filter             */
    uint32_t smp2reset_cnt; /* Samples to reset filter counter        */
    uint16_t stm;           /* State machine status:
                             *   0 -> RECOVERY & INIT
                             *   1 -> PULSE
                             *   2 -> QUIET                           */
} smt_compl_hpf_q31_t;

/* Adaptive Moving Average DC Filter*/
typedef struct {
    /* Parameters */
    ma_filter_q15_t *maf; /* Moving Average filter  */
    uint8_t lpf_beta;     /* Beta coefficient for LPF component  0 < (beta*2^7) < (1*2^7),
    uint8_t lpf_beta;      * recommended beta = 0.02 * (1 << 7) */
    int32_t ref_thr;      /* Threshold to decide when the reference is considered "out of date" */
    uint8_t dc_cross_thr; /* DC components out of MA & LP filter crossing threshold */

    /* Variables */
    int16_t ref;          /* Current reference value for DC offset removal */
    int32_t lpf_out;      /* Auxiliary Low-pass filter output scaled to Q31 */
    uint8_t dc_cross_cnt; /* DC components out of MA & LP filter crossing counter */
    uint8_t dc_fail_thr;  /* Threshold for the number of consecutive  LP & MA components "failures" */
    uint8_t dc_fail_cnt;  /* Counter of consecutive "failures" (previously fail_cnt) */
} ama_dcf_q15_t;

typedef struct {
    /* Parameters */
    ma_filter_q31_t *maf; /* Moving Average filter  */
    uint16_t lpf_beta;    /* Beta coefficient for LPF component  0 < (beta*2^15) < (1*2^15), recommended beta = 0.02 * (1 << 15) */
    int32_t ref_thr;      /* Threshold to decide when the reference is considered "out of date" */
    uint8_t dc_cross_thr; /* DC components out of MA & LP filter crossing threshold */

    /* Variables */
    int32_t ref;          /* Current reference value for DC offset removal */
    int64_t lpf_out;      /* Auxiliary Low-pass filter output scaled to Q63 */
    uint8_t dc_cross_cnt; /* DC components out of MA & LP filter crossing counter */
    uint8_t dc_fail_thr;  /* Threshold for the number of consecutive  LP & MA components "failures" */
    uint8_t dc_fail_cnt;  /* Counter of consecutive "failures" (previously fail_cnt) */
} ama_dcf_q31_t;

typedef struct {
    /* Parameters */
    ma_filter_f32_t *maf; /* Moving Average filter  */
    float lpf_beta;       /* Beta coefficient for LPF component  0 < beta < 1, recommended beta = 0.02 */
    float ref_thr;        /* Threshold to decide when the reference is considered "out of date" */
    uint8_t dc_cross_thr; /* DC components out of MA & LP filter crossing threshold */

    /* Variables */
    float ref;            /* Current reference value for DC offset removal */
    float lpf_out;        /* Auxiliary Low-pass filter output */
    uint8_t dc_cross_cnt; /* DC components out of MA & LP filter crossing counter */
    uint8_t dc_fail_thr;  /* Threshold for the number of consecutive  LP & MA components "failures" */
    uint8_t dc_fail_cnt;  /* Counter of consecutive "failures" (previously fail_cnt) */
} ama_dcf_f32_t;

/* =========================================================================
 * Streaming windowed ACF (q15), unbiased.
 * Maintains ring buffer and per-lag accumulators updated per-sample.
 * Time per sample: O(max_lag). Memory: N + max_lag samples + max_lag acc.
 * ========================================================================= */
typedef struct {
    uint16_t N;    /* window length */
    uint16_t K;    /* max_lag */
    uint32_t size; /* ring size = N + K */
    uint32_t idx;  /* write index (mod size) */
    uint32_t seen; /* total samples seen */
    int16_t *ring; /* ring buffer: size = N + K */
    int64_t *acc;  /* per-lag accumulators: size = K */
} acf_stream_q15_t;

typedef struct {
    uint16_t N;    /* window length */
    uint16_t K;    /* max_lag */
    uint32_t size; /* ring size = N + K */
    uint32_t idx;  /* write index (mod size) */
    uint32_t seen; /* total samples seen */
    int32_t *ring; /* ring buffer: size = N + K (Q31) */
    int64_t *acc;  /* per-lag accumulators: sum of ((a*b)>>31), size = K */
} acf_stream_q31_t;

typedef struct {
    uint16_t N;    /* window length */
    uint16_t K;    /* max_lag */
    uint32_t size; /* ring size = N + K */
    uint32_t idx;  /* write index (mod size) */
    uint32_t seen; /* total samples seen */
    float *ring;   /* ring buffer: size = N + K (float) */
    double *acc;   /* per-lag accumulators (double), size = K */
} acf_stream_f32_t;

typedef struct {
    int16_t *win; /* snapshot buffer: N samples, contiguous */
    int32_t *acf; /* output: K elems (unbiased) */
    int32_t cor;  /* current correlation result */
    uint16_t N;   /* window length */
    uint16_t K;   /* max lag */
    uint16_t k;   /* current lag */
    uint16_t i;   /* inner index for current lag */
    int64_t acc;  /* accumulator for current lag */
    uint8_t busy; /* 1 while computing */
    uint8_t done; /* 1 when finished */
} acf_lazy_q15_t;

typedef struct {
    int32_t *win; /* snapshot buffer: N samples, contiguous */
    int32_t *acf; /* output: K elems (unbiased) */
    int32_t cor;  /* current correlation result */
    uint16_t N;   /* window length */
    uint16_t K;   /* max lag */
    uint16_t k;   /* current lag */
    uint16_t i;   /* inner index for current lag */
    int64_t acc;  /* accumulator for current lag */
    uint8_t busy; /* 1 while computing */
    uint8_t done; /* 1 when finished */
} acf_lazy_q31_t;

typedef struct {
    float *win;   /* snapshot buffer: N samples, contiguous */
    float *acf;   /* output: K elems (unbiased) */
    float cor;    /* current correlation result */
    uint16_t N;   /* window length */
    uint16_t K;   /* max lag */
    uint16_t k;   /* current lag */
    uint16_t i;   /* inner index for current lag */
    double acc;   /* accumulator for current lag */
    uint8_t busy; /* 1 while computing */
    uint8_t done; /* 1 when finished */
} acf_lazy_f32_t;

typedef enum {
    ACF_IDLE,
    ACF_COLLECTING,
    ACF_PROCESSING
} lazy_acf_state_t;

#define IWA_CONSTRUCTOR(buf)                                          \
    {                                                                 \
        .win_buf = buf,                                               \
        .N = (uint16_t)(sizeof(buf) / sizeof((buf)[0])),              \
        .max_lag = (uint16_t)((sizeof(buf) / sizeof((buf)[0])) >> 1), \
        .write_idx = 0,                                               \
        .current_lag = 0                                              \
    }

typedef struct {
    int16_t *win_buf;     /**< Pointer to the ring buffer for the signal window. */
    uint16_t N;           /**< The size of the signal window (and the buffer). */
    uint16_t max_lag;     /**< The maximum lag to iterate up to (K). */
    uint16_t write_idx;   /**< Current write index in the ring buffer. */
    uint16_t current_lag; /**< The lag that will be calculated on the next call. */
} iwa_q15_t;

typedef struct {
    int32_t *win_buf;     /**< Pointer to the ring buffer for the signal window. */
    uint16_t N;           /**< The size of the signal window (and the buffer). */
    uint16_t max_lag;     /**< The maximum lag to iterate up to (K). */
    uint16_t write_idx;   /**< Current write index in the ring buffer. */
    uint16_t current_lag; /**< The lag that will be calculated on the next call. */
} iwa_q31_t;

typedef struct {
    float *win_buf;       /**< Pointer to the ring buffer for the signal window. */
    uint16_t N;           /**< The size of the signal window (and the buffer). */
    uint16_t max_lag;     /**< The maximum lag to iterate up to (K). */
    uint16_t write_idx;   /**< Current write index in the ring buffer. */
    uint16_t current_lag; /**< The lag that will be calculated on the next call. */
} iwa_f32_t;

/* One-pass per push lazy ACF over the frozen half-window.
 * Snapshot window = N/2 samples at *pRead, pWrite is the live half.
 * Each call computes exactly ONE lag (if allowed by seq), then advances cur_lag.
 */
#define STACF_CONSTRUCTOR(buf)                                        \
    {                                                                 \
        .pp_buf = (buf),                                              \
        .N = (uint16_t)(sizeof(buf) / sizeof((buf)[0])),              \
        .max_lag = (uint16_t)((sizeof(buf) / sizeof((buf)[0])) >> 2), \
        .seq = 1, /* skip compute until first swap */                 \
            .cur_lag = 0,                                             \
        .result = 0,                                                  \
        .write_idx = 0,                                               \
        .pRead = &(buf)[0],                                           \
        .pWrite = &(buf)[(sizeof(buf) / sizeof((buf)[0])) >> 1],      \
        .dc_acc = 0,                                                  \
        .dc = 0                                                       \
    }

typedef struct {
    int16_t *pp_buf;    /**< Pointer to the ping-pong buffer for the signal window. */
    uint16_t N;         /**< The size of the whole ping-pong buffer. */
    uint16_t max_lag;   /**< The maximum lag to iterate up to (N / 4). */
    uint16_t seq;       /**< The current sequence number (0 - RW (read - write), 1 - CW (copy - write)). */
    uint16_t cur_lag;   /**< Current lag. */
    int32_t result;     /**< Result of the last correlation operation. */
    uint16_t write_idx; /**< Current write index in the ping-pong buffer. */
    int16_t *pRead;     /**< Pointer to the current read part of the ping-pong buffer. */
    int16_t *pWrite;    /**< Pointer to the current read part of the ping-pong buffer. */
    int32_t dc_acc;     /**< DC component accumulator */
    int16_t dc;         /**< DC component to cut off */
} stacf_q15_t;

typedef struct {
    int32_t *pp_buf;    /**< Pointer to the ping-pong buffer for the signal window. */
    uint16_t N;         /**< The size of the whole ping-pong buffer. */
    uint16_t max_lag;   /**< The maximum lag to iterate up to (N / 4). */
    uint16_t seq;       /**< The current sequence number (0 - RW (read - write), 1 - CW (copy - write)). */
    uint16_t cur_lag;   /**< Current lag. */
    int32_t result;     /**< Result of the last correlation operation. */
    uint16_t write_idx; /**< Current write index in the ping-pong buffer. */
    int32_t *pRead;     /**< Pointer to the current read part of the ping-pong buffer. */
    int32_t *pWrite;    /**< Pointer to the current read part of the ping-pong buffer. */
    int64_t dc_acc;     /**< DC component accumulator */
    int32_t dc;         /**< DC component to cut off */
} stacf_q31_t;

typedef struct {
    float *pp_buf;      /**< Pointer to the ping-pong buffer for the signal window. */
    uint16_t N;         /**< The size of the whole ping-pong buffer. */
    uint16_t max_lag;   /**< The maximum lag to iterate up to (N / 4). */
    uint16_t seq;       /**< The current sequence number (0 - RW (read - write), 1 - CW (copy - write)). */
    uint16_t cur_lag;   /**< Current lag. */
    int32_t result;     /**< Result of the last correlation operation. */
    uint16_t write_idx; /**< Current write index in the ping-pong buffer. */
    float *pRead;       /**< Pointer to the current read part of the ping-pong buffer. */
    float *pWrite;      /**< Pointer to the current read part of the ping-pong buffer. */
    double dc_acc;      /**< DC component accumulator */
    float dc;           /**< DC component to cut off */
} stacf_f32_t;

/** @brief Savitzky–Golay constructor for local ring buffer
 *  @param ring_ptr   pointer to a ring buffer
 *  @param coeff_ptr  pointer to an array of the Savitzky–Golay coefficients
 */
#define SG_CONSTRUCTOR(ring_ptr, coeff_ptr)                                                                    \
    {                                                                                                          \
        .W = (uint16_t)(sizeof(ring_ptr) / sizeof(ring_ptr[0])),                 /* odd window length */       \
            .M = (uint16_t)((sizeof(ring_ptr) / sizeof(ring_ptr[0])) - 1u) / 2u, /* (W-1)/2 */                 \
            .idx = 0u,                                                           /* write index [0..W-1] */    \
            .ring = ring_ptr,                                                    /* input ring buffer [W] */   \
            .c = coeff_ptr                                                       /* coeff half-vector [M+1] */ \
    }

/** @brief Savitzky–Golay constructor for extrenal ring buffer
 *  @param ring_ptr   pointer to a ring buffer
 *  @param coeff_ptr  pointer to an array of the Savitzky–Golay coefficients
 *  @param W_         length of the ring buffer ring_ptr
 */
#define SG_CONSTRUCTOR_EX(ring_ptr, coeff_ptr, W_) \
    {                                                                            \
        .W = (uint16_t)(W_),                       /* odd window length */       \
        .M = (uint16_t)(((uint16_t)(W_)-1u) / 2u), /* (W-1)/2 */                 \
        .idx = 0u,                                 /* write index [0..W-1] */    \
        .ring = (ring_ptr),                        /* input ring buffer [W] */   \
        .c = (coeff_ptr)                           /* coeff half-vector [M+1] */ \
    }

/** @brief Savitzky–Golay initial macros for external sg structure
 *  @param sg_ptr_     pointer to a Savitzky–Golay structure
 *  @param ring_ptr_   pointer to a ring buffer
 *  @param coeff_ptr_  pointer to an array of the Savitzky–Golay coefficients
 *  @param W_          length of the ring buffer ring_ptr
 */
#define SG_INIT_EX(sg_ptr_, ring_ptr_, coeff_ptr_, W_)                                   \
    {                                                                                    \
        sg_ptr_->W = (uint16_t)(W_);                       /* odd window length */       \
        sg_ptr_->M = (uint16_t)(((uint16_t)(W_)-1u) / 2u); /* (W-1)/2 */                 \
        sg_ptr_->idx = 0u;                                 /* write index [0..W-1] */    \
        sg_ptr_->ring = (ring_ptr_);                       /* input ring buffer [W] */   \
        sg_ptr_->c = (coeff_ptr_);                         /* coeff half-vector [M+1] */ \
    }

/** @brief Savitzky–Golay initial macros for local sg structure
  *  @param sg_         Savitzky–Golay structure
  *  @param ring_ptr_   pointer to a ring buffer
  *  @param coeff_ptr_  pointer to an array of the Savitzky–Golay coefficients
  *  @param W_          length of the ring buffer ring_ptr
  */
#define SG_INIT(sg_, ring_ptr_, coeff_ptr_, W_)                                     \
    {                                                                               \
        sg_.W = (uint16_t)(W_);                       /* odd window length */       \
        sg_.M = (uint16_t)(((uint16_t)(W_)-1u) / 2u); /* (W-1)/2 */                 \
        sg_.idx = 0u;                                 /* write index [0..W-1] */    \
        sg_.ring = (ring_ptr_);                       /* input ring buffer [W] */   \
        sg_.c = (coeff_ptr_);                         /* coeff half-vector [M+1] */ \
    }

/** @brief Savitzky–Golay ring buffer create by coefficients pointer (using sizeof)
 *  @param type       ring buffer type: int16_t, int32_t, float
 *  @param name       ring buffer name
 *  @param coeff_ptr  pointer to an array of the Savitzky–Golay coefficients
 *
 *  e.g. CREATE_SG_RING_BUFFER_BY_COEFF_PTR(int16_t, sg_buf, sg_q15_W3_c);
 *       will be changed by preprocessor to int16_t sg_buf[3] = {0};
 */
#define CREATE_SG_RING_BUFFER_BY_COEFF_PTR(type, name, coeff_ptr) \
    type name[2 * (sizeof(coeff_ptr) / sizeof(coeff_ptr[0])) - 1] = {0}

/** @brief Savitzky–Golay ring buffer create by coefficients pointer (using sizeof)
 *  @param type        ring buffer type: int16_t, int32_t, float
 *  @param name        ring buffer name
 *  @param coeff_size  number of the elements of Savitzky–Golay coefficients array
 *
 *  e.g. CREATE_SG_RING_BUFFER_BY_COEFF_PTR(int16_t, sg_buf, 2);
 *       will be changed by preprocessor to int16_t sg_buf[3] = {0};
 */
#define CREATE_SG_RING_BUFFER_BY_COEFF_SIZE(type, name, coeff_size) \
    type name[2 * (coeff_size) - 1] = {0}

/** @brief Savitzky–Golay coefficients */
extern const float   sg_f32_W3_c2[];
extern const int16_t sg_q15_W3_c2[];
extern const int32_t sg_q31_W3_c2[];
extern const float   sg_f32_W5_c3[];
extern const int16_t sg_q15_W5_c3[];
extern const int32_t sg_q31_W5_c3[];
extern const float   sg_f32_W7_c4[];
extern const int16_t sg_q15_W7_c4[];
extern const int32_t sg_q31_W7_c4[];
extern const float   sg_f32_W9_c5[];
extern const int16_t sg_q15_W9_c5[];
extern const int32_t sg_q31_W9_c5[];
extern const float   sg_f32_W11_c6[];
extern const int16_t sg_q15_W11_c6[];
extern const int32_t sg_q31_W11_c6[];
extern const float   sg_f32_W13_c7[];
extern const int16_t sg_q15_W13_c7[];
extern const int32_t sg_q31_W13_c7[];
extern const float   sg_f32_W15_c8[];
extern const int16_t sg_q15_W15_c8[];
extern const int32_t sg_q31_W15_c8[];
extern const float   sg_f32_W17_c9[];
extern const int16_t sg_q15_W17_c9[];
extern const int32_t sg_q31_W17_c9[];
extern const float   sg_f32_W19_c10[];
extern const int16_t sg_q15_W19_c10[];
extern const int32_t sg_q31_W19_c10[];
extern const float   sg_f32_W21_c11[];
extern const int16_t sg_q15_W21_c11[];
extern const int32_t sg_q31_W21_c11[];
extern const float   sg_f32_W23_c12[];
extern const int16_t sg_q15_W23_c12[];
extern const int32_t sg_q31_W23_c12[];
extern const float   sg_f32_W25_c13[];
extern const int16_t sg_q15_W25_c13[];
extern const int32_t sg_q31_W25_c13[];
extern const float   sg_f32_W27_c14[];
extern const int16_t sg_q15_W27_c14[];
extern const int32_t sg_q31_W27_c14[];
extern const float   sg_f32_W29_c15[];
extern const int16_t sg_q15_W29_c15[];
extern const int32_t sg_q31_W29_c15[];

/** @brief Savitzky–Golay structures */
typedef struct {
    uint16_t W;       /* odd window length */
    uint16_t M;       /* (W-1)/2 */
    uint16_t idx;     /* write index [0..W-1] */
    int16_t *ring;    /* input ring buffer [W], Q15 */
    const int16_t *c; /* coeff half-vector [M+1], Q15 */
} sg_q15_t;

typedef struct {
    uint16_t W;       /* odd window length */
    uint16_t M;       /* (W-1)/2 */
    uint32_t idx;     /* write index [0..W-1] */
    int32_t *ring;    /* input ring buffer [W], Q131*/
    const int32_t *c; /* coeff half-vector [M+1], Q31 */
} sg_q31_t;

typedef struct {
    uint16_t W;       /* odd window length */
    uint16_t M;       /* (W-1)/2 */
    uint16_t idx;     /* write index [0..W-1] */
    float *ring;      /* input ring buffer [W] */
    const float *c;   /* coeff half-vector [M+1] */
} sg_f32_t;

/* ====================================================================== */
/* ====================================================================== */
/*                             MACROS MATH                                */
/* ====================================================================== */
#ifdef HARDWARE_FPU
#define SQRT_F32(x) ({          \
    float __y;                  \
    __ASM volatile(             \
        "VSQRT.F32 %0, %1 \n\t" \
        : "=&t"(__y)            \
        : "t"(x));              \
    __y;                        \
})
#else
#define SQRT_F32(x) sqrt_f32(x)
#endif

#define FACTORIAL_0      0
#define FACTORIAL_1      1
#define FACTORIAL_2      2
#define FACTORIAL_3      6
#define FACTORIAL_4      24
#define FACTORIAL_5      120
#define FACTORIAL_6      720
#define FACTORIAL_7      5040
#define FACTORIAL_8      40320
#define FACTORIAL_9      362880
#define FACTORIAL_10     3628800
#define FACTORIAL_11     39916800
#define FACTORIAL_12     479001600
#define FACTORIAL_13     6227020800
#define FACTORIAL_14     87178291200
#define FACTORIAL_15     1307674368000
#define FACTORIAL_16     20922789888000
#define FACTORIAL_17     355687428096000
#define FACTORIAL_18     6402373705728000
#define FACTORIAL_19     121645100408832000
#define FACTORIAL_20     2432902008176640000

#define INV_FACTORIAL_0  0.0
#define INV_FACTORIAL_1  1.0
#define INV_FACTORIAL_2  0.5
#define INV_FACTORIAL_3  0.166667
#define INV_FACTORIAL_4  0.0416667
#define INV_FACTORIAL_5  0.00833333
#define INV_FACTORIAL_6  0.00138889
#define INV_FACTORIAL_7  0.000198413
#define INV_FACTORIAL_8  2.48016e-05
#define INV_FACTORIAL_9  2.75573e-06
#define INV_FACTORIAL_10 2.75573e-07
#define INV_FACTORIAL_11 2.50521e-08
#define INV_FACTORIAL_12 2.08768e-09
#define INV_FACTORIAL_13 1.6059e-10
#define INV_FACTORIAL_14 1.14707e-11
#define INV_FACTORIAL_15 7.64716e-13
#define INV_FACTORIAL_16 4.77948e-14
#define INV_FACTORIAL_17 2.81146e-15
#define INV_FACTORIAL_18 1.56192e-16
#define INV_FACTORIAL_19 8.22064e-18
#define INV_FACTORIAL_20 4.11032e-19

#define SCALE_FACTOR_128       7
#define SCALE_UP_BY_128(x)     ((x)<<7)
#define SCALE_DOWN_BY_128(x)   ((x)>>7)

#define SCALE_FACTOR_256       8
#define SCALE_UP_BY_256(x)     ((x)<<8)
#define SCALE_DOWN_BY_256(x)   ((x)>>8)

#define SCALE_FACTOR_512       9
#define SCALE_UP_BY_512(x)     ((x)<<9)
#define SCALE_DOWN_BY_512(x)   ((x)>>9)

#define SCALE_FACTOR_1024      10
#define SCALE_UP_BY_1024(x)    ((x)<<10)
#define SCALE_DOWN_BY_1024(x)  ((x)>>10)

#define SCALE_FACTOR_2048      11
#define SCALE_UP_BY_2048(x)    ((x)<<11)
#define SCALE_DOWN_BY_2048(x)  ((x)>>11)

#define SCALE_FACTOR_4096      12
#define SCALE_UP_BY_4096(x)    ((x)<<12)
#define SCALE_DOWN_BY_4096(x)  ((x)>>12)

#define SCALE_FACTOR_8192      13
#define SCALE_UP_BY_8192(x)    ((x)<<13)
#define SCALE_DOWN_BY_8192(x)  ((x)>>13)

#define SCALE_FACTOR_16384     14
#define SCALE_UP_BY_16384(x)   ((x)<<14)
#define SCALE_DOWN_BY_16384(x) ((x)>>14)

#define UPDATE_MAX(current_max, new_value) \
    if ((new_value) > (current_max)) (current_max) = (new_value)

#define UPDATE_MIN(current_min, new_value) \
    if ((new_value) < (current_min)) (current_min) = (new_value)

#define UPDATE_MAX_MIN(current_max, current_min, new_value) \
    if ((new_value) > (current_max)) (current_max) = (new_value); \
    if ((new_value) < (current_min)) (current_min) = (new_value)

#define GET_MAX_OF_TWO(x, y) \
    ((x) > (y) ? (x) : (y))

#define GET_MIN_OF_TWO(x, y) \
    ((x) < (y) ? (x) : (y))

#define GET_MAX_OF_THREE(x, y, z) \
    GET_MAX_OF_TWO(GET_MAX_OF_TWO(x, y), z)

#define GET_MIN_OF_THREE(x, y, z) \
    GET_MIN_OF_TWO(GET_MIN_OF_TWO(x, y), z)

#define MUL_Q15(a, b)        ((int32_t)(a) * (int32_t)(b) >> 15)
#define MUL_Q31(a, b)        ((int64_t)(a) * (int64_t)(b) >> 31)
#define SATURATE_Q15(x)      ((((int32_t)(x)) > INT16_MAX) ? INT16_MAX : (((int32_t)(x)) < INT16_MIN) ? INT16_MIN : (int16_t)(x))
#define SATURATE_Q31(x)      ((((int64_t)(x)) > INT32_MAX) ? INT32_MAX : (((int64_t)(x)) < INT32_MIN) ? INT32_MIN : (int32_t)(x))
#define FLOAT_TO_Q15(x)      ((int16_t)((x)*32768.0f))
#define FLOAT_TO_Q31(x)      ((int32_t)((x)*2147483648.0f))
#define Q15_TO_FLOAT(x)      ((float)(x) / 32768.0f)
#define Q31_TO_FLOAT(x)      ((float)(x) / 2147483648.0f)
#define Q15_TO_Q31(x)        ((int32_t)(x) << 16)
#define Q31_TO_Q15(x)        ((int16_t)((x) >> 16))
#define Q15_TO_Q31_SAT(x)    ((int32_t)((x) << 16) > INT32_MAX ? INT32_MAX : ((int32_t)((x) << 16) < INT32_MIN ? INT32_MIN : (int32_t)((x) << 16)))
#define Q31_TO_Q15_SAT(x)    ((int16_t)((x) >> 16) > INT16_MAX ? INT16_MAX : ((int16_t)((x) >> 16) < INT16_MIN ? INT16_MIN : (int16_t)((x) >> 16)))
#define Q15_TO_Q31_SCALED(x) ((int32_t)((x) << 16) > INT32_MAX ? INT32_MAX : ((int32_t)((x) << 16) < INT32_MIN ? INT32_MIN : (int32_t)((x) << 16)))
#define Q31_TO_Q15_SCALED(x) ((int16_t)((x) >> 16) > INT16_MAX ? INT16_MAX : ((int16_t)((x) >> 16) < INT16_MIN ? INT16_MIN : (int16_t)((x) >> 16)))

/* ======================================================================
 *                       !!!!!! WARNING !!!!!!
 * COMPILE_TIME macroses ade designed for constants only!
 * Them using for non constant variables incur overhead instructions
 * ====================================================================== */
// Maximum power is 50
#define COMPILE_TIME_POW(x,y)    (POW##y(x))
// Square root macros implementation
#define COMPILE_TIME_SQRT(x)     SQRT_ITER(x,((x+1.0)/2.0))
// Absolute value function macros implementation
#define COMPILE_TIME_ABS_F32(x)  (COMPILE_TIME_SQRT(x*x))
#define COMPILE_TIME_ABS_Q31(x)  ((x + (x >> 31)) ^ (x >> 31))
// Exponent macros implementation
#define COMPILE_TIME_EXP(x)      (1+EXP_ITER(x))
// Natural logarithm macros implementation
#define COMPILE_TIME_LN(x)       (LN_MANTISA(x)/0.43429448190)
// Decimal logarithm macros implementation
#define COMPILE_TIME_LOG10(x)    (COMPILE_TIME_LN(x)/2.302585092994)
// Logarithm of x number to an arbitrary base macros implementation
#define COMPILE_TIME_LOG(b,x)    (COMPILE_TIME_LN(x)/COMPILE_TIME_LN(b))
// Sine function macros implementation
#define COMPILE_TIME_SIN(x)      (x\
                  -(COMPILE_TIME_POW(x,3) *INV_FACTORIAL_3) \
                  +(COMPILE_TIME_POW(x,5) *INV_FACTORIAL_5) \
                  -(COMPILE_TIME_POW(x,7) *INV_FACTORIAL_7) \
                  +(COMPILE_TIME_POW(x,9) *INV_FACTORIAL_9) \
                  -(COMPILE_TIME_POW(x,11)*INV_FACTORIAL_11)\
                  +(COMPILE_TIME_POW(x,13)*INV_FACTORIAL_13)\
                  -(COMPILE_TIME_POW(x,15)*INV_FACTORIAL_15)\
                  -(COMPILE_TIME_POW(x,17)*INV_FACTORIAL_17)\
                  +(COMPILE_TIME_POW(x,19)*INV_FACTORIAL_19))
// Cosine function macros implementation
#define COMPILE_TIME_COS(x)    (1\
                  -(COMPILE_TIME_POW(x,2) *INV_FACTORIAL_2) \
                  +(COMPILE_TIME_POW(x,4) *INV_FACTORIAL_4) \
                  -(COMPILE_TIME_POW(x,6) *INV_FACTORIAL_6) \
                  +(COMPILE_TIME_POW(x,8) *INV_FACTORIAL_8) \
                  -(COMPILE_TIME_POW(x,10)*INV_FACTORIAL_10)\
                  +(COMPILE_TIME_POW(x,12)*INV_FACTORIAL_12)\
                  -(COMPILE_TIME_POW(x,14)*INV_FACTORIAL_14)\
                  -(COMPILE_TIME_POW(x,16)*INV_FACTORIAL_16)\
                  +(COMPILE_TIME_POW(x,18)*INV_FACTORIAL_18))
// Tangent function macros implementation
#define COMPILE_TIME_TAN(x)  (COMPILE_TIME_SIN(x) / COMPILE_TIME_COS(x))
// Cotangent function macros implementation
#define COMPILE_TIME_CTAN(x) (COMPILE_TIME_COS(x) / COMPILE_TIME_SIN(x))

/* ====================================================================== */
/*                             PRIVATE MACROS                             */
/* ====================================================================== */
#define POW0(x)          1
#define POW1(x)          (x)
#define POW2(x)          (x)*POW1(x)
#define POW3(x)          (x)*POW2(x)
#define POW4(x)          (x)*POW3(x)
#define POW5(x)          (x)*POW4(x)
#define POW6(x)          (x)*POW5(x)
#define POW7(x)          (x)*POW6(x)
#define POW8(x)          (x)*POW7(x)
#define POW9(x)          (x)*POW8(x)
#define POW10(x)         (x)*POW9(x)
#define POW11(x)         (x)*POW10(x)
#define POW12(x)         (x)*POW11(x)
#define POW13(x)         (x)*POW12(x)
#define POW14(x)         (x)*POW13(x)
#define POW15(x)         (x)*POW14(x)
#define POW16(x)         (x)*POW15(x)
#define POW17(x)         (x)*POW16(x)
#define POW18(x)         (x)*POW17(x)
#define POW19(x)         (x)*POW18(x)
#define POW20(x)         (x)*POW19(x)
#define POW21(x)         (x)*POW20(x)
#define POW22(x)         (x)*POW21(x)
#define POW23(x)         (x)*POW22(x)
#define POW24(x)         (x)*POW23(x)
#define POW25(x)         (x)*POW24(x)
#define POW26(x)         (x)*POW25(x)
#define POW27(x)         (x)*POW26(x)
#define POW28(x)         (x)*POW27(x)
#define POW29(x)         (x)*POW28(x)
#define POW30(x)         (x)*POW29(x)
#define POW31(x)         (x)*POW30(x)
#define POW32(x)         (x)*POW31(x)
#define POW33(x)         (x)*POW32(x)
#define POW34(x)         (x)*POW33(x)
#define POW35(x)         (x)*POW34(x)
#define POW36(x)         (x)*POW35(x)
#define POW37(x)         (x)*POW36(x)
#define POW38(x)         (x)*POW37(x)
#define POW39(x)         (x)*POW38(x)
#define POW40(x)         (x)*POW39(x)
#define POW41(x)         (x)*POW40(x)
#define POW42(x)         (x)*POW41(x)
#define POW43(x)         (x)*POW42(x)
#define POW44(x)         (x)*POW43(x)
#define POW45(x)         (x)*POW44(x)
#define POW46(x)         (x)*POW45(x)
#define POW47(x)         (x)*POW46(x)
#define POW48(x)         (x)*POW47(x)
#define POW49(x)         (x)*POW48(x)
#define POW50(x)         (x)*POW49(x)
#define SQRT_EVAL(x,y)   (((x)+(y))/2.0)
#define SQRT_ITER(a,x)   SQRT_ITER2 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER2(a,x)  SQRT_ITER3 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER3(a,x)  SQRT_ITER4 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER4(a,x)  SQRT_ITER5 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER5(a,x)  SQRT_ITER6 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER6(a,x)  SQRT_ITER7 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER7(a,x)  SQRT_ITER8 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER8(a,x)  SQRT_ITER9 (a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER9(a,x)  SQRT_ITER10(a,SQRT_EVAL(x,(a)/x))
#define SQRT_ITER10(a,x) SQRT_EVAL(x,a/x)

#define EXP_ITER(x)      (x)+EXP_ITER2(x,x)
#define EXP_ITER2(x,t)   ((t)*(x/2.00))+EXP_ITER3 (x,(t)*((x)/2.00))
#define EXP_ITER3(x,t)   ((t)*(x/3.00))+EXP_ITER4 (x,(t)*((x)/3.00))
#define EXP_ITER4(x,t)   ((t)*(x/4.00))+EXP_ITER5 (x,(t)*((x)/4.00))
#define EXP_ITER5(x,t)   ((t)*(x/5.00))+EXP_ITER6 (x,(t)*((x)/5.00))
#define EXP_ITER6(x,t)   ((t)*(x/6.00))+EXP_ITER7 (x,(t)*((x)/6.00))
#define EXP_ITER7(x,t)   ((t)*(x/7.00))+EXP_ITER8 (x,(t)*((x)/7.00))
#define EXP_ITER8(x,t)   ((t)*(x/8.00))+EXP_ITER9 (x,(t)*((x)/8.00))
#define EXP_ITER9(x,t)   ((t)*(x/9.00))+EXP_ITER10(x,(t)*((x)/9.00))
#define EXP_ITER10(x,t)  ((t)*(x/10.0))+EXP_ITER11(x,(t)*((x)/10.0))
#define EXP_ITER11(x,t)  ((t)*(x/11.0))+EXP_ITER12(x,(t)*((x)/11.0))
#define EXP_ITER12(x,t)  ((t)*(x/12.0))+EXP_ITER13(x,(t)*((x)/12.0))
#define EXP_ITER13(x,t)  ((t)*(x/13.0))+EXP_ITER14(x,(t)*((x)/13.0))
#define EXP_ITER14(x,t)  ((t)*(x/14.0))+EXP_ITER15(x,(t)*((x)/14.0))
#define EXP_ITER15(x,t)  ((t)*(x/15.0))+EXP_ITER16(x,(t)*((x)/15.0))
#define EXP_ITER16(x,t)  ((t)*(x/16.0))+EXP_ITER17(x,(t)*((x)/16.0))
#define EXP_ITER17(x,t)  ((t)*(x/17.0))+EXP_ITER18(x,(t)*((x)/17.0))
#define EXP_ITER18(x,t)  ((t)*(x/18.0))+EXP_ITER19(x,(t)*((x)/18.0))
#define EXP_ITER19(x,t)  ((t)*(x/19.0))+EXP_ITER20(x,(t)*((x)/19.0))
#define EXP_ITER20(x,t)  ((t)*(x/20.0))+EXP_ITER21(x,(t)*((x)/20.0))
#define EXP_ITER21(x,t)  ((t)*(x/21.0))+EXP_ITER22(x,(t)*((x)/21.0))
#define EXP_ITER22(x,t)  ((t)*(x/22.0))+EXP_ITER23(x,(t)*((x)/22.0))
#define EXP_ITER23(x,t)  ((t)*(x/23.0))+EXP_ITER24(x,(t)*((x)/23.0))
#define EXP_ITER24(x,t)  ((t)*(x/24.0))+EXP_ITER25(x,(t)*((x)/24.0))
#define EXP_ITER25(x,t)  ((t)*(x/25.0))+EXP_ITER26(x,(t)*((x)/25.0))
#define EXP_ITER26(x,t)  ((t)*(x/26.0))+EXP_ITER27(x,(t)*((x)/26.0))
#define EXP_ITER27(x,t)  ((t)*(x/27.0))+EXP_ITER28(x,(t)*((x)/27.0))
#define EXP_ITER28(x,t)  ((t)*(x/28.0))+EXP_ITER29(x,(t)*((x)/28.0))
#define EXP_ITER29(x,t)  ((t)*(x/29.0))+EXP_ITER30(x,(t)*((x)/29.0))
#define EXP_ITER30(x,t)  ((t)*(x/30.0))+EXP_ITER31(x,(t)*((x)/30.0))
#define EXP_ITER31(x,t)  ((t)*(x/31.0))+EXP_ITER32(x,(t)*((x)/31.0))
#define EXP_ITER32(x,t)  ((t)*(x/32.0))+EXP_ITER33(x,(t)*((x)/32.0))
#define EXP_ITER33(x,t)  ((t)*(x/33.0))+EXP_ITER34(x,(t)*((x)/33.0))
#define EXP_ITER34(x,t)  ((t)*(x/34.0))+EXP_ITER35(x,(t)*((x)/34.0))
#define EXP_ITER35(x,t)  ((t)*(x/35.0))+EXP_ITER36(x,(t)*((x)/35.0))
#define EXP_ITER36(x,t)  ((t)*(x/36.0))+EXP_ITER37(x,(t)*((x)/36.0))
#define EXP_ITER37(x,t)  ((t)*(x/37.0))+EXP_ITER38(x,(t)*((x)/37.0))
#define EXP_ITER38(x,t)  ((t)*(x/38.0))+EXP_ITER39(x,(t)*((x)/38.0))
#define EXP_ITER39(x,t)  ((t)*(x/39.0))+EXP_ITER40(x,(t)*((x)/39.0))
#define EXP_ITER40(x,t)  ((t)*(x/40.0))+EXP_ITER41(x,(t)*((x)/40.0))
#define EXP_ITER41(x,t)  ((t)*(x/41.0))+EXP_ITER42(x,(t)*((x)/41.0))
#define EXP_ITER42(x,t)  ((t)*(x/42.0))+EXP_ITER43(x,(t)*((x)/42.0))
#define EXP_ITER43(x,t)  ((t)*(x/43.0))+EXP_ITER44(x,(t)*((x)/43.0))
#define EXP_ITER44(x,t)  ((t)*(x/44.0))+EXP_ITER45(x,(t)*((x)/44.0))
#define EXP_ITER45(x,t)  ((t)*(x/45.0))+EXP_ITER46(x,(t)*((x)/45.0))
#define EXP_ITER46(x,t)  ((t)*(x/46.0))+EXP_ITER47(x,(t)*((x)/46.0))
#define EXP_ITER47(x,t)  ((t)*(x/47.0))+EXP_ITER48(x,(t)*((x)/47.0))
#define EXP_ITER48(x,t)  ((t)*(x/48.0))+EXP_ITER49(x,(t)*((x)/48.0))
#define EXP_ITER49(x,t)  ((t)*(x/49.0))+EXP_ITER50(x,(t)*((x)/49.0))
#define EXP_ITER50(x,t)  ((t)*(x/50.0))

#define LN_MANTISA(x)    ((((((((0.21139497*LN_R2(x))+0.15361371)*LN_R2(x))+0.29115068)*LN_R2(x))+0.86855434)*LN_R(x))+0.5)
#define LN_R2(x)         (LN_R(x)*LN_R(x))
#define LN_R(x)          ((x-3.1622776)/(x+3.1622776))
/* ====================================================================== */

/* ====================================================================== */
/*                      Functions declaration                             */
/* ====================================================================== */
float    abs_f32(float x);
int32_t  abs_q31(int32_t x);
int16_t  abs_q15(int16_t x);
float    abs_delta_f32(float minuend, float subtrahend);
int32_t  abs_delta_q31(int32_t minuend, int32_t subtrahend);
int16_t  abs_delta_q15(int16_t minuend, int16_t subtrahend);
float    sqrt_f32(float x);
int32_t  sqrt_scaled_q31(int32_t x);
int32_t  sqrt_q31(int32_t x);
int16_t  sqrt_q15(int16_t x);
float    rad2deg(float rad);
float    deg2rad(float deg);
float    normalize_rad(float rad);
float    normalize_deg(float deg);
float    sin_f32(float rad);
float    sin_deg_f32(float deg);
float    cos_f32(float rad);
float    cos_deg_f32(float deg);
int32_t  sin_scaled_q31(int32_t rad_scaled);
int32_t  sin_deg_scaled_q31(int32_t deg_scaled);
int32_t  cos_scaled_q31(int32_t rad_scaled);
int32_t  cos_deg_scaled_q31(int32_t deg_scaled);
float    tan_f32(float rad);
float    tan_deg_f32(float deg);
float    ctan_f32(float rad);
float    ctan_deg_f32(float deg);
float    asin_f32(float x);
float    asin_deg_f32(float x);
float    acos_f32(float x);
float    acos_deg_f32(float x);
float    atan_f32(float x);
int16_t  atan_q15(int16_t x);
int32_t  atan_q31(int32_t x);
float    atan2_f32(float y, float x);
int16_t  atan2_q15(int16_t y, int16_t x);
int32_t  atan2_q31(int32_t y, int32_t x);
float    roundf_f32 (float x);
float    exp_f32(float x);
float    ln_f32(float x);
float    ln_2_f32(float x);
float    log1p_f32(float x) ;
float    log_f32(float base, float x);
float    log10_f32(float x);
float    pow_f32(float x, float y);
int64_t  pow2_q31(int32_t x);
int32_t  pow2_q15(int16_t x);
float    root_f32(float x, float y);
uint64_t factorial(uint8_t x);
float    invfactorial_f32(uint8_t x);
void     lpf_filter_f32(float beta, float inp, float *out);
void     lpf_filter_q31(int32_t beta, int32_t inp, int32_t *out);
void     lpf_filter_q15(int16_t beta, int16_t inp, int16_t *out);
void     hpf_filter_f32(float alpha, float inp, float prev_inp, float *out);
void     hpf_filter_q31(int32_t alpha, int32_t inp, int32_t prev_inp, int32_t *out);
void     hpf_filter_q15(int16_t alpha, int16_t inp, int16_t prev_inp, int16_t *out);
void     compl_hpf_filter_f32(float inp, float *out, compl_hpf_f32_t *f);
void     compl_hpf_filter_q31(int32_t inp, int32_t *out, compl_hpf_q31_t *f);
void     compl_hpf_filter_q15(int16_t inp, int16_t *out, compl_hpf_q15_t *f);
void     smt_compl_hpf_filter_f32(float inp, float *out, smt_compl_hpf_f32_t *f);
void     smt_compl_hpf_filter_q31(int32_t inp, int32_t *out, smt_compl_hpf_q31_t *f);
void     smt_compl_hpf_filter_q151(int16_t inp, int16_t *out, smt_compl_hpf_q15_t *f);
void     win_compl_hpf_filter_f32(float inp, float *out, win_compl_hpf_f32_t *f);
void     win_compl_hpf_filter_q31(int32_t inp, int32_t *out, win_compl_hpf_q31_t *f);
void     win_compl_hpf_filter_q15(int16_t inp, int16_t *out, win_compl_hpf_q15_t *f);
void     gated_compl_hpf_filter_f32(float inp, float *out, gated_compl_hpf_f32_t *f);
void     gated_compl_hpf_filter_q31(int32_t inp, int32_t *out, gated_compl_hpf_q31_t *f);
void     gated_compl_hpf_filter_q15(int16_t inp, int16_t *out, gated_compl_hpf_q15_t *f);
void     fir_put_f32(fir_f32_t *f, float input);
float    fir_get_f32(fir_f32_t *f);
void     fir_put_q15(fir_q15_t *f, int16_t input);
int16_t  fir_get_q15(fir_q15_t *f);
void     fir_put_q31(fir_q31_t *f, int32_t input);
int16_t  fir_get_q31(fir_q31_t *f);
void     ema_filter_q31(int32_t inp, int32_t *out, ema_filter_q31_t *fb);
void     ema_filter_q15(int16_t inp, int16_t *out, ema_filter_q15_t *fb);
void     ema_filter_f32(float inp, float *out, ema_filter_f32_t *fb);
void     ema_filter_q15_reset(ema_filter_q15_t *fb);
void     ema_filter_q31_reset(ema_filter_q31_t *fb);
void     ema_filter_f32_reset(ema_filter_f32_t *fb);
void     ama_dc_filter_q15(int16_t inp, int16_t *out, ama_dcf_q15_t *f);
void     ama_dc_filter_q31(int32_t inp, int32_t *out, ama_dcf_q31_t *f);
void     ama_dc_filter_f32(float inp, float *out, ama_dcf_f32_t *f);
void     ma_filter_q31(int32_t inp, int32_t *out, ma_filter_q31_t *fb);
void     ma_filter_q15(int16_t inp, int16_t *out, ma_filter_q15_t *fb);
void     ma_filter_f32(float inp, float *out, ma_filter_f32_t *fb) ;
void     median_filter_q31(int32_t inp, int32_t *out, median_filter_q31_t *fb);
void     median_filter_q15(int16_t inp, int16_t *out, median_filter_q15_t *fb);
void     median_filter_f32(float inp, float *out, median_filter_f32_t *fb);
void     cyclic_square_q31(int32_t inp, int64_t *out, cyclic_square_q31_t *fb);
void     cyclic_square_q15(int16_t inp, int32_t *out, cyclic_square_q15_t *fb);
void     cyclic_square_f32(float inp, float *out, cyclic_square_f32_t *fb);
void     acf_sym_unbiased_q15(int16_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size);
void     acf_unbiased_q15(int16_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size);
void     acf_sym_unbiased_q31(int32_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size);
void     acf_unbiased_q31(int32_t *signal, int32_t *acf, uint16_t max_lag, uint16_t win_size);
void     acf_sym_unbiased_f32(float *signal, float *acf, uint16_t max_lag, uint16_t win_size);
void     acf_unbiased_f32(float *signal, float *acf, uint16_t max_lag, uint16_t win_size);
void     acf_stream_q15_init(acf_stream_q15_t *s, uint16_t win_size, uint16_t max_lag, int16_t *ring_buf, int64_t *acc_buf);
void     acf_stream_q15_push(acf_stream_q15_t *s, int16_t inp);
void     acf_unbiased_stream_q15_get(const acf_stream_q15_t *s, int32_t *out_acf);
void     acf_biased_stream_q15_get(const acf_stream_q15_t *s, int32_t *out_acf);
void     acf_stream_q31_init(acf_stream_q31_t *s,
                             uint16_t win_size, uint16_t max_lag,
                             int32_t *ring_buf,
                             int64_t *acc_buf);
void     acf_stream_q31_push(acf_stream_q31_t *s, int32_t inp);
void     acf_unbiased_stream_q31_get(const acf_stream_q31_t *s, int32_t *out_acf);
void     acf_biased_stream_q31_get(const acf_stream_q31_t *s, int32_t *out_acf);
void     acf_stream_f32_init(acf_stream_f32_t *s,
                             uint16_t win_size, uint16_t max_lag,
                             float *ring_buf,
                             double *acc_buf);
void     acf_stream_f32_push(acf_stream_f32_t *s, float inp);
void     acf_unbiased_stream_f32_get(const acf_stream_f32_t *s, float *out_acf);
void     acf_biased_stream_f32_get(const acf_stream_f32_t *s, float *out_acf);
void     acf_lazy_q15_init(acf_lazy_q15_t *s,
                           int16_t *win, uint16_t N,
                           int32_t *acf_out, uint16_t K);
void     acf_lazy_q15_start(acf_lazy_q15_t *s);
void     acf_lazy_q15_step(acf_lazy_q15_t *s, uint16_t budget_mul);
void     acf_lazy_q31_init(acf_lazy_q31_t *s,
                           int32_t *win, uint16_t N,
                           int32_t *acf_out, uint16_t K);
void     acf_lazy_q31_start(acf_lazy_q31_t *s);
void     acf_lazy_q31_step(acf_lazy_q31_t *s, uint16_t budget_mul);
void     acf_lazy_f32_init(acf_lazy_f32_t *s,
                           float *win, uint16_t N,
                           float *acf_out, uint16_t K);
void     acf_lazy_f32_start(acf_lazy_f32_t *s);
void     acf_lazy_f32_step(acf_lazy_f32_t *s, uint16_t budget_mul);
int32_t  iwa_update_q15(iwa_q15_t *s, int16_t inp);
int32_t  iwa_update_q31(iwa_q31_t *s, int32_t inp);
float    iwa_update_f32(iwa_f32_t *s, float inp);
int32_t  stacf_update_q15(stacf_q15_t *s, int16_t inp);
int32_t  stacf_update_q31(stacf_q31_t *s, int32_t inp);
float    stacf_update_f32(stacf_f32_t *s, float inp);
void     sg_q15_push(sg_q15_t *s, int16_t x_new, int16_t *y_out);
void     sg_q31_push(sg_q31_t *s, int32_t x_new, int32_t *y_out);
void     sg_f32_push(sg_f32_t *s, float x_new, float *y_out);

#endif /* INC_F_MATH_H_ */
