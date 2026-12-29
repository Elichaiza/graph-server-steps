# Graph Server: from an algorithm to a concurrent server

A C++ project that finds the strongly connected components of a graph with Kosaraju's algorithm, and turns that algorithm, step by step, into a TCP server for many clients.

**Built with:** C++11 · TCP sockets · POSIX threads · Mutexes and condition variables · gprof · Linux

*Assignment from the Operating Systems course, Ariel University. I later revised the last two steps, with Claude as a coding assistant.*

For a more complete server in the same spirit, see [mst-server](https://github.com/Elichaiza/mst-server).

## The steps

| Folder | What it adds |
|---|---|
| `Q1` | Kosaraju's algorithm |
| `Q2` | Four ways to store the graph, compared with gprof |
| `Q3` | Commands for building and changing the graph |
| `Q4` | A server that handles several clients with `select` |
| `Q5`, `Q6` | A Reactor library, and the server built on it |
| `Q7` | A thread for each client, with a mutex around the graph |
| `Q8`, `Q9` | A Proactor library, and the server built on it |
| `Q10` | A monitor thread, woken by a condition variable when one component starts or stops holding at least half of the graph |

## Run the final server

You need Linux, `g++` and `make`.

```sh
cd Q10
make
./q10_Vector_List
```

From another terminal, run `nc localhost 9034`:

```
Newgraph 5 5
1 2
2 3
3 1
3 4
4 5
Kosaraju
```

The server answers:

```
3 components
1 2 3 
4 
5 
```

| Command | What it does |
|---|---|
| `Newgraph <vertices> <edges>` | Replaces the shared graph; the edges follow, one in each line |
| `Newedge <from> <to>` | Adds an edge |
| `Removeedge <from> <to>` | Removes an edge |
| `Kosaraju` | Returns the strongly connected components |

## Limits

- `Q1` to `Q8` are kept close to how they were submitted. In `Q4` and `Q6`, the edges of a new graph are typed on the server's side, and up to `Q7` the components are printed there too.
- All the clients share one graph, which is kept in memory only.
- There is no authentication.
