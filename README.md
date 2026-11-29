# WISE (Wise Is (a) Simulation Engine)
C++26, SFML3 ECS engine, testing with gtest

- Sparse and dense set storage of components for O(1) lookup and removal and amortized O(1) insertion
- Component ID generation using static counters and template specialization
- Component registry for runtime retrieval of component pools
- Entity queries using variadic template specialization and returning forward iterators 
    - Entity queries respect specified constness

Future additions:
- Component concept for compile time validation and type constraining
- System registry to reduce redundant entity queries by matching systems which query for the same components
- Physics-based collision or gravity simulations
- IMGUI debug UI