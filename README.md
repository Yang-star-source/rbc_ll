# rbc-ll
Low level programming for robocon competition

## Framework

Arduino provide simplicity but lack of control. ESP-IDF provide more control but it's difficult.

Software Development Philosophy:

- Make it work (simplest)
- Make it right (refactor for maintainability)
- Make it fast (optimize the speed)

Hence low level programming development can apply these flows :

| Options | Framework | freeRTOS ? | microROS | difficulty |
| -- | -- | -- | -- | -- |
| 1 | arduino | no | `micro_ros_arduino` | easiest |
| 2 | arduino | yes | `micro_ros_arduino` | medium |
| 3 | arduino-idf | yes | `micro_ros_espidf_component` | hard |
| 4 | idf | yes | `micro_ros_espidf_component` | hardest |

### What is freeRTOS ?

It's called real-time operating system. It help you to manage process like "which core does which task at which time".

Can we develop without freeRTOS ?

Theoretically yes, but this only increase difficulty when deal with Interrupt Service Routines(ISR),
which when a sensor require data which need immediate CPU resources, how you handle that without corrupt current task ?
Your arduino development will be nightmare since the difficulty will grow nearly exponentially as number of ISRs increased.

### What is microROS ?

It's ROS inside ESP32, we need the publisher, subscriber and timer to handle communication between laptop and esp32.

Can we develop without microROS ?

Theoretically yes also, but same issue as freeRTOS, the development difficulty will significantly increased as communication get complex.

### Workflow

Experienced user should start development on option 2 since it is the bare minimum that "make it work".
Only absolute beginner start option 1.
By using arduino framework, the `driver` codes will nearly identical, grab the testing codes from electrical department and save it inside `test`, this would be useful when some components is not working and easy to debug.

As option 2 was done, conditionally start `arduino-idf`, this step is apply `make it fast` philosophy.
Don't optimize whole things at once, just start with a little and record the observation.

Create a tabular report format like this :

```
Framework : arduino-idf

Optimize : third-party library

Abstract :
    
    Third party library prioritize single core CPU, which is not thread safe in dual-core env in ESP32

Methodology :

    Third party use ...

    I use  ...

Result :
    
    | choice        | memory | exec-time | safety | ... |
    | third party   | ...kb  | ...ms     | ...    | ... |
    | mine          | ...kb  | ...ms     | ...    | ... |

Discussion :
    
    ...

Conclusion :
    
    ...
```

### Opinion of different framework

Since freeRTOS just use the same from ESP-IDF, I think there might not be a huge difference between `arduino` and `arduino-idf`.
The version we are likely to build is arduino framework using idf libraries with same execution speed.

However, there exist a reason such that `Arduino` framework **not suitable at all** and at least need `arduino-idf` is **memory**.

**microROS consume a lot of memory** even it is "micro". 
We are likely to face **Out Of Memory (OOM)** issues if we just assume unlimited memory during development.

Arduino generalize the development that could apply to almost all microcontroller, but it **doesn't specialize** hardware.

microROS on idf significantly greater than microros on arduino in terms of **memory consumption**, **concurrency** and **configuration control**. 

| Features | microROS Arduino | microROS IDF |
| -- | -- | -- |
| Execution speed | same | same |
| Memory | high(include full Arduino) | low(use only what needed) |
| Concurrency | signle task by default | multitask with freeRTOS |
| Configuration | No | full control |

Concurency can easily be solved I think, and we are likely no need system level configuration.
But memory usage is pain because Arduino framework doesn't specialize esp32 and it's too general making it load too much unnecessarily.

The transition of `arduino` to `arduino-idf` doesn't modify core logic too much, just adjust a little while freeRTOS architecture and drivers will just remain the same. This is a good news since we could use microROS idf without modifying too much arduino codes when OOM occur.


