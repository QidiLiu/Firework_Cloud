# 0. Main Function

- **FUNCTION**: Convert normal point cloud or mesh into [firework cloud](../object_model/firework_cloud.md).
- **INPUT**: normal point cloud
- **OUTPUT**: firework cloud
- **SUBFUNC**:  
    - [load point cloud](1_load_point_cloud.md)
    - [decompose shape with CoACD](2_decompose_shape.md)
    - [analyse and simplify components](3_analyse_and_simplify_components.md)
    - [calculate explosion distance and point color](4_calculate_explosion.md)
    - [construct firework cloud](5_construct_firework_cloud.md)
- **STRUCTURE**:   
    ![](0_main_function_structure.excalidraw.png)
