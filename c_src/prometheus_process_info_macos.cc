#include "prometheus_process_info.h"
#include <cstdio>

namespace Prometheus
{
    static struct proc_taskinfo proc_pidtaskinfo(pid_t pid)
    {
        struct proc_taskinfo pti;
        if (PROC_PIDTASKINFO_SIZE == proc_pidinfo(pid, PROC_PIDTASKINFO, 0, &pti, PROC_PIDTASKINFO_SIZE))
        {
            return pti;
        }
        else
        {
            throw ProcessInfoException();
        }
    }
    
    int ProcessInfo::get_fds_total()
    {
        int total_size = proc_pidinfo(pid, PROC_PIDLISTFDS, 0, 0, 0);
        if (total_size < 0)
        {
            throw ProcessInfoException();
        }

        return total_size / PROC_PIDLISTFD_SIZE;
    }

    void ProcessInfo::set_proc_stat()
    {
        const auto &pti = proc_pidtaskinfo(pid);

        threads_total = pti.pti_threadnum;
        vm_bytes = pti.pti_virtual_size;
        rm_bytes = pti.pti_resident_size;
    }
}
