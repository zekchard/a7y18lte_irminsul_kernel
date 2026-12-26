/* SPDX-License-Identifier: GPL-2.0 */
/*
 * POC Selector: Linux 4.4 compatibility shims.
 *
 * poc_selector.c / poc_selector.h / poc_sync.h are meant to stay identical
 * on every kernel POC is ported to; everything that differs because of the
 * host kernel version lives here.  Each shim either maps a newer helper onto
 * its 4.4 predecessor or supplies a helper 4.4 does not have.
 *
 * Only symbols that genuinely do not exist in 4.4 are macro-replaced, so no
 * in-tree 4.4 code can be affected by these definitions: this header is
 * included only from kernel/sched/poc_selector.h, which is guarded by
 * CONFIG_SCHED_POC_SELECTOR.
 */
#ifndef _KERNEL_SCHED_POC_COMPAT_H
#define _KERNEL_SCHED_POC_COMPAT_H

#ifdef CONFIG_SCHED_POC_SELECTOR

#include <linux/cpu.h>
#include <linux/bitops.h>
#include <linux/kernel.h>
#include <linux/jump_label.h>
#include <linux/rcupdate.h>
#include <linux/sysctl.h>
#include <linux/sched.h>

/*
 * task_struct::cpus_ptr arrived in 5.3.  4.4 spells the same expression
 * tsk_cpus_allowed(tsk), so the POC sources use that here; there is no token
 * substitution possible because 4.4's cpus_allowed is an embedded cpumask_t
 * rather than a pointer.
 */

/*
 * Asymmetric CPU capacity gate.
 *
 * 6.12 expresses "this system is big.LITTLE/hybrid" as
 * sched_asym_cpucap_active(), driven by SD_ASYM_CPUCAPACITY domains.  4.4
 * defines SD_ASYM_CPUCAPACITY but never sets it, and instead keeps HMP state
 * separate, so there is nothing to read.  We detect the condition ourselves
 * from arch_scale_cpu_capacity() and record it here (see
 * poc_detect_asym_capacity()); the result can be overridden at runtime by
 * kernel.sched_poc_ignore_asym.
 */
extern bool sched_poc_asym_active;

static __always_inline bool sched_asym_cpucap_active(void)
{
	return sched_poc_asym_active;
}

/*
 * Idle CPU predicates.
 *
 * 4.4 has only idle_cpu() ("the idle task is running here"), which is what
 * its own select_idle_sibling() has always used.  available_idle_cpu() and
 * sched_idle_cpu() are therefore both folded onto it: this keeps 4.4's
 * existing placement behaviour exactly, rather than inventing a notion of
 * "a SCHED_IDLE task is running" that 4.4's wakeup path never had.
 */
#define available_idle_cpu(cpu)	idle_cpu(cpu)
#define sched_idle_cpu(cpu)	idle_cpu(cpu)

/*
 * cpus_read_lock()/cpus_read_unlock() arrived in 4.6; 4.4 spells the same
 * CPU-hotplug read-side critical section get_online_cpus()/put_online_cpus().
 */
#define cpus_read_lock()	get_online_cpus()
#define cpus_read_unlock()	put_online_cpus()

/* rcu_read_lock_any_held() arrived in 4.14. */
#define rcu_read_lock_any_held()	rcu_read_lock_held()

/*
 * static_branch_{enable,disable}_cpuslocked() arrived in 4.6.  4.4 has no
 * cpus-locked variants; the callers here already hold the hotplug read lock
 * via the cpus_read_lock() shim above, so the plain helpers are correct.
 */
#define static_branch_enable_cpuslocked(x)	static_branch_enable(x)
#define static_branch_disable_cpuslocked(x)	static_branch_disable(x)

/*
 * register_sysctl_init() arrived in 4.6.
 *
 * Newer kernels size the table with ARRAY_SIZE(), so POC's
 * sched_poc_sysctls[] has no NULL-procname sentinel entry.  4.4's
 * register_sysctl() walks the array until a zeroed entry, so append one
 * on a private copy (which the registered header keeps referencing).
 */
#include <linux/slab.h>

static inline struct ctl_table_header *
poc_register_sysctl_init(const char *path, struct ctl_table *table, size_t n)
{
	struct ctl_table *copy;
	struct ctl_table_header *hdr;

	copy = kmalloc(sizeof(*copy) * (n + 1), GFP_KERNEL);
	if (!copy)
		return ERR_PTR(-ENOMEM);
	memcpy(copy, table, sizeof(*copy) * n);
	memset(&copy[n], 0, sizeof(*copy));

	hdr = register_sysctl(path, copy);
	if (IS_ERR(hdr))
		kfree(copy);
	return hdr;
}

#define register_sysctl_init(path, table) \
	poc_register_sysctl_init((path), (table), ARRAY_SIZE(table))

/*
 * SYSCTL_ZERO/SYSCTL_ONE arrived in 4.19.  They point at the 0 and 1 bounds
 * used by proc_*vec_minmax(); defined in poc_selector.c.
 */
extern int sched_poc_sysctl_zero;
extern int sched_poc_sysctl_one;
#define SYSCTL_ZERO	(&sched_poc_sysctl_zero)
#define SYSCTL_ONE	(&sched_poc_sysctl_one)

/*
 * proc_douintvec_minmax() arrived in 4.6.  4.4 has proc_dointvec_minmax()
 * but only the unbounded proc_douintvec(); routing through the signed
 * minmax helper keeps the 0/1 clamp the handlers rely on.  The handlers
 * store an int, so the signed/unsigned mismatch of the target is moot.
 */
#define proc_douintvec_minmax	proc_dointvec_minmax

/*
 * cpumask_last() arrived in 4.10.
 */
static inline unsigned int cpumask_last(const struct cpumask *srcp)
{
	return (unsigned int)find_last_bit(cpumask_bits(srcp), nr_cpumask_bits);
}

/*
 * sched_cluster_active() and the L2-sharing domains behind it arrived with
 * CONFIG_SCHED_CLUSTER, which 4.4 does not have.  The key therefore stays
 * permanently off: POC's cluster prefetch and cluster-local search paths are
 * simply never taken on this kernel.  Declared here rather than in
 * poc_selector.c so that every translation unit sees the same definition;
 * __maybe_unused keeps the sched files that never reference it quiet.
 */
static __maybe_unused DEFINE_STATIC_KEY_FALSE(sched_cluster_active);

/*
 * The 6.x scoped-guard API (guard()/scoped_guard() with cleanup attributes).
 * 4.4 has neither, so these are rebuilt from GCC's cleanup attribute: the
 * guard variable's scope exit runs rcu_read_unlock(), which is what makes an
 * early return inside the guarded region safe.
 *
 * Both forms expand to a declaration, so the use site must be at the top of
 * its block -- the kernel is built with -std=gnu89 and
 * -Wdeclaration-after-statement.
 */
struct poc_rcu_guard {
	int unused;
};

static inline struct poc_rcu_guard poc_rcu_guard_open(void)
{
	rcu_read_lock();
	return (struct poc_rcu_guard) { 0 };
}

static inline void poc_rcu_guard_close(struct poc_rcu_guard *g)
{
	rcu_read_unlock();
}

/* guard(rcu)(); -- the caller's () initialises the guard variable. */
#define guard(name)							\
	struct poc_##name##_guard __UNIQUE_ID(poc_guard)			\
		__attribute__((cleanup(poc_##name##_guard_close))) =	\
		poc_##name##_guard_open

/*
 * scoped_guard(rcu) { ... } -- upstream is a for-loop, which gnu89 forbids
 * because it declares a variable in the initialiser.  "declaration; if (1)"
 * is the gnu89 spelling of the same thing, with the one difference that the
 * guard is then held until the end of the enclosing block instead of only
 * until the end of the braced body.  POC uses it as the last statement of a
 * loop body, where the two are indistinguishable.
 */
#define scoped_guard(name)						\
	struct poc_##name##_guard __UNIQUE_ID(poc_guard)			\
		__attribute__((cleanup(poc_##name##_guard_close))) =	\
		poc_##name##_guard_open(); if (1)

#endif /* CONFIG_SCHED_POC_SELECTOR */

#endif /* _KERNEL_SCHED_POC_COMPAT_H */
