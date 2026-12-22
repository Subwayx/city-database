# City Database

Compare vector and linked-list operations on cities. Each record has a name, two coordinates, a population and a country. Use single-word names and countries. Coordinates are planar, so the distance is in coordinate units.

```sh
c++ -std=c++17 main.cpp -o cities
./cities
```

Choose 1 to insert Rome at (3, 4) with a sample population of 500 and country Italy. Choose 7 and enter (2, 3). The expected distance is 1.41. Choose 0 to exit.

Use a new filename when exporting. CSV import only populates the vector in this coursework version. For a fair comparison, enter records via option 1 in a fresh session. Single-operation timings are illustrative and may round down to zero.
