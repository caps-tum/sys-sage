#include <boost/ut.hpp>

#include <sys-sage.hpp>

using namespace boost::ut;
using namespace sys_sage;

#ifdef PROC_CPUINFO

static suite<"cpuinfo"> _ = []
{
    Core core;
    Thread thread{&core, 0};

    core.SetFreq(42.0);
    expect(that % 42.0 == core.GetFreq());
    expect(that % 42.0 == thread.GetFreq());

    core.SetFreq(0);
    int rval = thread.RefreshFreq();
    expect(that % rval == 0); // expect that reading /proc/cpuinfo succeedes for CPU 0
    expect(that % thread.GetFreq() != 0); // expect that the frequency has actually been updated
};

#endif
