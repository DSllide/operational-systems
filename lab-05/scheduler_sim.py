from collections import deque


PROCESSES = [(1, 0, 5), (2, 1, 3), (3, 2, 1), (4, 4, 2)]


def nonpreemptive(processes, priority):
    waiting = list(processes)
    timeline = []
    time = 0
    while waiting:
        ready = [process for process in waiting if process[1] <= time]
        if not ready:
            time = min(process[1] for process in waiting)
            continue
        process = min(ready, key=priority)
        waiting.remove(process)
        pid, _, duration = process
        timeline.append((pid, time, time + duration))
        time += duration
    return timeline


def round_robin(processes, quantum):
    arrivals = deque(sorted(processes, key=lambda process: (process[1], process[0])))
    ready = deque()
    remaining = {pid: duration for pid, _, duration in processes}
    timeline = []
    time = 0

    while arrivals or ready:
        if not ready:
            time = max(time, arrivals[0][1])
        while arrivals and arrivals[0][1] <= time:
            ready.append(arrivals.popleft()[0])

        pid = ready.popleft()
        duration = min(remaining[pid], quantum)
        timeline.append((pid, time, time + duration))
        time += duration
        remaining[pid] -= duration

        while arrivals and arrivals[0][1] <= time:
            ready.append(arrivals.popleft()[0])
        if remaining[pid]:
            ready.append(pid)
    return timeline


def report(label, processes, timeline):
    print(label)
    print("  " + " ".join(f"P{pid}[{start},{finish})" for pid, start, finish in timeline))
    starts = {}
    finishes = {}
    for pid, start, finish in timeline:
        starts.setdefault(pid, start)
        finishes[pid] = finish

    total_wait = total_turnaround = total_response = 0
    for pid, arrival, duration in sorted(processes):
        turnaround = finishes[pid] - arrival
        wait = turnaround - duration
        response = starts[pid] - arrival
        total_wait += wait
        total_turnaround += turnaround
        total_response += response
        print(f"  P{pid}: start={starts[pid]} finish={finishes[pid]}  "
              f"W={wait} T={turnaround} R={response}")

    count = len(processes)
    switches = sum(left[0] != right[0] for left, right in zip(timeline, timeline[1:]))
    print(f"  Середнє: W={total_wait / count:.2f}  "
          f"T={total_turnaround / count:.2f}  R={total_response / count:.2f}")
    print(f"  Змін процесу: {switches}")


def compare(processes):
    report("FCFS", processes, nonpreemptive(processes, lambda p: (p[1], p[0])))
    report("SJF", processes, nonpreemptive(processes, lambda p: (p[2], p[1], p[0])))
    report("Round-Robin (q=2)", processes, round_robin(processes, 2))


if __name__ == "__main__":
    print("Чотири процеси")
    compare(PROCESSES)
    print("\nП'ять процесів")
    compare([*PROCESSES, (5, 3, 4)])
    print("\nПорівняння квантів")
    for quantum in (1, 2, 4):
        report(f"Round-Robin (q={quantum})", PROCESSES, round_robin(PROCESSES, quantum))
