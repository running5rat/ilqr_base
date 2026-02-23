## TODO List


### 1.getNearestNode()
(1) determine acceptable kappa range, calculate feasible domain of kappa, heading and pos_x/y.
### 2.downSample()
(1) settle heading / kappa numerical range.

(2) determine the resolution of heading and kappa. 
### 3.hashMap(unorded_set) for state and node address
(1) unordered_set<StateIndexSequence, Addr> hash_map_;
    State contains 2DoF Pos, headingAngle (kappa is not state)
(2) first to inside 'init()' determine the range of x,y,heading, secondy define the hash function using range of the three.
### 4.address alignment of set and priority_queue



### Attached
If kappa is not enough, using BSpine or other spine curve following hybrid a* may help.
