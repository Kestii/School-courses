// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <utility>
#include <limits>
#include <source_location>
#include <unordered_map>
#include <map>
#include <memory>
#include <set>

// Type for beacon IDs
using BeaconID = std::string;
using Name = std::string;

// Return value for cases where required beacon was not found
BeaconID const NO_BEACON= "--NO_BEACON--";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "-- NO_NAME --";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for color (RGB)
struct Color
{
    int r = NO_VALUE;
    int g = NO_VALUE;
    int b = NO_VALUE;
};

// Equality and non-equality comparisons for Colors
inline bool operator==(Color c1, Color c2) { return c1.r == c2.r && c1.g == c2.g && c1.b == c2.b; }
inline bool operator!=(Color c1, Color c2) { return !(c1==c2); }

// Return value for cases where color was not found
Color const NO_COLOR = {NO_VALUE, NO_VALUE, NO_VALUE};

// Type for light transmission cost (used only in the second assignment)
using Cost = int;

// Return value for cases where cost is unknown
Cost const NO_COST = NO_VALUE;

// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};


class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // A operations

    // Estimate of performance: O(log n)
    // Short rationale for estimate: Insertion to std::map (alphabetically) and std::multiset (brightness) are both O(log n), other operations are O(1) average
    bool add_beacon(BeaconID id, Name const& name, Coord xy, Color color);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Hash map stores its size, so just returning that value
    int beacon_count();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Must deallocate/destroy all n beacon objects from all data structures
    void clear_beacons();

    // Estimate of performance: O(1)
    // Short rationale for estimate: Just returning existing vector, no iteration needed
    std::vector<BeaconID> all_beacons();

    // Estimate of performance: O(1) average case
    // Short rationale for estimate: Hash table provides direct access to beacon by ID
    Name get_name(BeaconID id);

    // Estimate of performance: O(1) average case
    // Short rationale for estimate: Hash table provides direct access to beacon by ID
    Coord get_coordinates(BeaconID id);

    // Estimate of performance: O(1) average case
    // Short rationale for estimate: Hash table provides direct access to beacon by ID
    Color get_color(BeaconID id);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Map keeps beacons alphabetically sorted, must iterate through all n beacons to build the result vector, which is then returned.
    std::vector<BeaconID> beacons_alphabetically();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Multiset keeps beacons brightness-sorted, we must go through all n beacons to build result vector
    std::vector<BeaconID> beacons_brightness_increasing();

    // Estimate of performance: O(1)
    // Short rationale for estimate: Multiset is sorted, so minimum is just getting element from beginning
    BeaconID min_brightness();

    // Estimate of performance: O(1)
    // Short rationale for estimate: Multiset is sorted, so maximum is always at the end.
    BeaconID max_brightness();

    // Estimate of performance: O(n + k log k) where k is number of matching beacons
    // Short rationale for estimate: Must check all beacons and then add from those to vector, which are of the correct name.
    std::vector<BeaconID> find_beacons(Name const& name);

    // Estimate of performance: O(log n) average case
    // Short rationale for estimate: Must remove old name from map and insert new name, both are O(log n) in balanced tree
    bool change_beacon_name(BeaconID id, Name const& newname);

    // Estimate of performance: O(d) where d is depth of beam chain
    // Short rationale for estimate: Recursive function follows the target chain to check if adding beam would create a cycle
    bool add_lightbeam(BeaconID sourceid, BeaconID targetid);

    // Estimate of performance: O(k log k) where k is number of light sources
    // Short rationale for estimate: Vector of incoming sources is already stored in data structure so we just need to sort it before returning
    std::vector<BeaconID> get_lightsources(BeaconID id);

    // Estimate of performance: O(d) where d is depth of outgoing beam chain
    // Short rationale for estimate: Loop follows targetID pointers until reaching beacon with no target
    std::vector<BeaconID> path_outbeam(BeaconID id);

    // B operations

    // Estimate of performance: O(n) where n is number of beacons in incoming tree
    // Short rationale for estimate: Recursive DFS explores all branches to find longest path, visiting each beacon in incoming tree once
    std::vector<BeaconID> path_inbeam_longest(BeaconID id);

    // Estimate of performance: O(n) where n is number of beacons in incoming tree
    // Short rationale for estimate: BFS visits every beacon that has path to target beacon, processes each once to calculate average color
    Color total_color(BeaconID id);

    // Estimate of performance: O(m) where m is number of fibres from each intersectionpoint
    // Short rationale for estimate: Must check if fibre already exists by iterating through existing fibres from xpoint1
    bool add_fibre(Coord xpoint1, Coord xpoint2, Cost cost);

    // Estimate of performance: O(n log n) where n is number of xpoints
    // Short rationale for estimate: Must sort all intersection points by coordinates before returning
    std::vector<Coord> all_xpoints();

    // Estimate of performance: O(1) average case
    // Short rationale for estimate: Hash table lookup returns vector of adjacent fibres directly
    std::vector<std::pair<Coord, Cost>> get_fibres_from(Coord xpoint);

    // Estimate of performance: O(f log f) where f is number of fibres
    // Short rationale for estimate: Must sort all fibre pairs by their coordinate sums before returning
    std::vector<std::pair<Coord, Coord>> all_fibres();

    // Estimate of performance: O(m) where m is number of fibres from intersections
    // Short rationale for estimate: Must search through vectors of fibres to find and erase the specific fibre, then check if xpoints should be removed
    bool remove_fibre(Coord xpoint1, Coord xpoint2);

    // Estimate of performance: O(n) where n is total number of fibres
    // Short rationale for estimate: Must deallocate all fibres and xpoints from all data structures
    void clear_fibres();

    // Estimate of performance: O(V + E) where V is intersections, E is fibres
    // Short rationale for estimate: BFS might need to explore all xpoints and fibres in worst case to find any path
    std::vector<std::pair<Coord, Cost>> route_any(Coord fromxpoint, Coord toxpoint);


    // C operations

    // Estimate of performance: O(V + E) where V is intersection points and E is fibres
    // Short rationale for estimate: BFS finds shortest path by number of nodes (worst case needs to visit all xpoints and fibres)
    std::vector<std::pair<Coord, Cost>> route_least_xpoints(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance: O((V + E) log V) where V is intersectionpoints, E is fibres
    // Short rationale for estimate: Dijkstra visits each intersection once and each fibre once, with priority queue operations taking O(log V) per operation
    std::vector<std::pair<Coord, Cost>> route_fastest(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance: O(V + E) where V is xpoints, E is fibres
    // Short rationale for estimate: BFS explores graph to detect cycle, worst case visits all xpoints and checks all fibres once
    std::vector<Coord> route_fibre_cycle(Coord startxpoint);

private:

    // Data structure choises explained
    // - Beacons (unordered_map): O(1) average lookup/insert/delete by BeaconID
    // - Beacons_alphabetically (map): Maintains alphabetical order automatically (O(log n) operations)
    // - vector_beacons: O(1) return of all beacons without iteration
    // - beacon_brightness (multiset): Maintains brightness order automatically, O(1) min and max operations
    // - fibres_ (unordered_map): O(1) average lookup of adjacent intersections. can be used in many cases where travelsal is needed.
    // - fibres (vector): Stores all fibre pairs for all_fibres() function
    // - intersections (vector): Stores all xpoints for all_xpoints() function.

    bool is_cycle(BeaconID sourceID, BeaconID targetID); // checks if the new lightbeam would create a cycle
    std::vector<BeaconID> find_longest_inbeam(BeaconID current_id); // finds the longest inbeam to some beacon.
    std::vector<BeaconID> find_all_inbeams(BeaconID current_id);    // finds all the inbeams of some beacon
    std::vector<std::pair<Coord, Coord>> compare_coords(std::vector<std::pair<Coord, Coord>>&); // helps making the fibres in order.
    void add_fibre_intersections_checked(Coord c1, Coord c2, Cost cost); // adds a new fibre to datastructures.
    int calculate_brightness(Color color); // calculates the brightness of some beacon.

    struct Beacon
    {
        Name name; // beacons name.
        Coord coord; // beacons own position
        Color color; // beacons own color
        BeaconID beaconID; // beacons own id.
        BeaconID targetID; // to which the beacon sends light.
        std::vector<BeaconID> incoming_light_sources; // information which beacons directly transmit light to this beacon.
    };



    std::unordered_map<BeaconID, std::shared_ptr<Beacon>> Beacons;
    std::map<Name, std::shared_ptr<Beacon>> Beacons_alphabetically;
    std::vector<BeaconID> vector_beacons;
    std::vector<std::pair<Coord, Coord>> fibres;
    std::unordered_map<Coord, std::vector<std::pair<Coord,Cost>>, CoordHash> fibres_; // has all the fibres listed two times (both ways)
    std::vector<Coord> intersections;
    std::multiset<std::pair<int, BeaconID>> beacon_brightness;


};

#endif // DATASTRUCTURES_HH
