// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include <gtest/gtest.h>
#include <stub.h>

#include <QCoreApplication>
#include <QCommandLineParser>
#include <QProcess>
#include <QThreadPool>
#include <QDeadlineTimer>
#include <QString>
#include <QStringList>
#include <QByteArray>
#include <QIODevice>

#include <sys/wait.h>
#include <unistd.h>

extern "C" void __gcov_dump(void);

// Include viewapplication.cpp for the implementation
#include "../../logViewerAuth/viewapplication.cpp"

// Include main.cpp with main renamed to avoid symbol conflict
#define main test_logViewerAuth_main
#include "../../logViewerAuth/main.cpp"
#undef main

// ---- Stubs ----

static void stub_auth_process_app(const QCoreApplication &app)
{
    Q_UNUSED(app);
}

static QStringList stub_auth_positionalArgs_empty()
{
    return {};
}

static QStringList stub_auth_positionalArgs_two()
{
    return {"dmesg", "sharedkey"};
}

static void stub_auth_QProcess_start(const QString &program, const QStringList &arguments, QIODevice::OpenMode mode)
{
    Q_UNUSED(program);
    Q_UNUSED(arguments);
    Q_UNUSED(mode);
}

static bool stub_auth_waitForFinished(int msecs)
{
    Q_UNUSED(msecs);
    return true;
}

static bool stub_auth_isAttached()
{
    return false;
}

static bool stub_auth_create(int size)
{
    Q_UNUSED(size);
    return true;
}

static bool stub_auth_attach(QSharedMemory::AccessMode mode)
{
    Q_UNUSED(mode);
    return false;
}

// fork() 只保留调用线程，全局 QThreadPool 中登记的其余线程在子进程中并不存在，
// 子进程的 ~QCoreApplication 会永久等待这些“幽灵”线程退出（QThreadPool::waitForDone
// -> QThreadPoolPrivate::reset -> QThread::wait），父进程随之卡死在 waitpid。
// 在子进程中桩掉 waitForDone 跳过这次等待即可；父进程内存不受影响。
static bool stub_child_waitForDone(int msecs)
{
    Q_UNUSED(msecs);
    return true;
}

#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
static bool stub_child_waitForDone_deadline(QDeadlineTimer deadline)
{
    Q_UNUSED(deadline);
    return true;
}
#endif

// ---- Helper: run main() in forked child to avoid QCoreApplication conflict ----
static void runInChild(std::function<void()> func)
{
#if defined(__SANITIZE_ADDRESS__)
    // ASAN 进程 fork 出的子进程会在运行时内部锁上死锁，无法等到退出
    GTEST_SKIP() << "skip fork-based main test under AddressSanitizer";
#else
    pid_t pid = fork();
    ASSERT_GE(pid, 0);
    if (pid == 0) {
        // 全局线程池的工作线程未随 fork 复制，见上方 stub_child_waitForDone 注释
        Stub poolStub;
        poolStub.set((bool (QThreadPool::*)(int))ADDR(QThreadPool, waitForDone), stub_child_waitForDone);
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
        poolStub.set((bool (QThreadPool::*)(QDeadlineTimer))ADDR(QThreadPool, waitForDone),
                     stub_child_waitForDone_deadline);
#endif
        func();
        __gcov_dump();
        _exit(0);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    EXPECT_TRUE(WIFEXITED(status) && WEXITSTATUS(status) == 0);
#endif
}

// ---- Tests ----

TEST(LogViewerAuth_Main_UT, LogViewerAuth_Main_NoArgs)
{
    Stub stub;
    stub.set((void (QCommandLineParser::*)(const QCoreApplication &))ADDR(QCommandLineParser, process), stub_auth_process_app);
    stub.set((QStringList (QCommandLineParser::*)() const)ADDR(QCommandLineParser, positionalArguments), stub_auth_positionalArgs_empty);

    runInChild([]() {
        int argc = 1;
        char arg0[] = "test";
        char *argv[] = {arg0};
        test_logViewerAuth_main(argc, argv);
    });
}

TEST(LogViewerAuth_Main_UT, LogViewerAuth_Main_WithArgs)
{
    Stub stub;
    stub.set((void (QCommandLineParser::*)(const QCoreApplication &))ADDR(QCommandLineParser, process), stub_auth_process_app);
    stub.set((QStringList (QCommandLineParser::*)() const)ADDR(QCommandLineParser, positionalArguments), stub_auth_positionalArgs_two);
    stub.set((void (QProcess::*)(const QString &, const QStringList &, QIODevice::OpenMode))ADDR(QProcess, start), stub_auth_QProcess_start);
    stub.set(ADDR(QProcess, waitForFinished), stub_auth_waitForFinished);
    stub.set(ADDR(QSharedMemory, isAttached), stub_auth_isAttached);
    stub.set(ADDR(QSharedMemory, create), stub_auth_create);
    stub.set((bool (QSharedMemory::*)(QSharedMemory::AccessMode))ADDR(QSharedMemory, attach), stub_auth_attach);

    runInChild([]() {
        int argc = 1;
        char arg0[] = "test";
        char *argv[] = {arg0};
        test_logViewerAuth_main(argc, argv);
    });
}
