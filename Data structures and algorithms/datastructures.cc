// Datastructures.cc

#include "datastructures.hh"

#include <random>
#include <algorithm>
#include <memory>
#include <unordered_set>
#include <queue>
std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}



Datastructures::Datastructures()
{
    // Write any initialization you need here

}

Datastructures::~Datastructures()
{
    // Write any cleanup you need here

}

bool Datastructures::add_beacon(BeaconID id, const Name& name, Coord xy, Color color){

    if(Beacons.contains(id)){
        return false;
    }
    else{
        auto b = std::make_shared<Beacon>();
        b->name = name;
        b->coord = xy;
        b->color = color;
        b->beaconID = id;
        b->targetID = NO_BEACON;
        Beacons[id] = b;
        Beacons_alphabetically[b->name] = b;
        vector_beacons.push_back(b->beaconID);
        beacon_brightness.insert({calculate_brightness(color), id});
        return true;
    }
}

int Datastructures::beacon_count(){

    return Beacons.size();
}

void Datastructures::clear_beacons(){

    Beacons.clear(); //has O(n)
    vector_beacons.clear();
    beacon_brightness.clear();
    Beacons_alphabetically.clear();
}

std::vector<BeaconID> Datastructures::all_beacons(){

    return vector_beacons;
}

Name Datastructures::get_name(BeaconID id){

    return Beacons.at(id)->name; // on average constant O(1)
}

Coord Datastructures::get_coordinates(BeaconID id){

    return Beacons.at(id)->coord; // on average constant O(1)
}

Color Datastructures::get_color(BeaconID id){

    return Beacons.at(id)->color; // on average constant O(1)
}

std::vector<BeaconID> Datastructures::beacons_alphabetically(){

    std::vector<BeaconID> ids;

    for(auto &a : Beacons_alphabetically){ // O(n)
        ids.push_back(a.second->beaconID);
    }
    return ids;
}

std::vector<BeaconID> Datastructures::beacons_brightness_increasing(){

    std::vector<BeaconID> brightness_increasing; // O(n)
    for(auto& a : beacon_brightness){
        brightness_increasing.push_back(a.second);
    }
    return brightness_increasing;
}

BeaconID Datastructures::min_brightness(){

    BeaconID min_beacon = beacon_brightness.begin()->second; // O(1)
    return min_beacon;
}

BeaconID Datastructures::max_brightness(){

    BeaconID brightest_beacon = beacon_brightness.rbegin()->second;
    return brightest_beacon;
}

std::vector<BeaconID> Datastructures::find_beacons(Name const& name){

    std::vector<BeaconID> ids;
    for(auto& id : vector_beacons){
        if(Beacons[id]->name == name){
            ids.push_back(id);
        }
    }
    if(ids.size()!=0){
        std::sort(ids.begin(), ids.end());
    }
    return ids;
}

bool Datastructures::change_beacon_name(BeaconID id, const Name& newname){

    if(Beacons.contains(id)){
        Name& old_name = Beacons.at(id)->name;
        Beacons_alphabetically.erase(old_name);
        Beacons.at(id)->name = newname;
        Beacons_alphabetically[newname] = Beacons.at(id);
        return true;
    }
    return false;

}

bool Datastructures::add_lightbeam(BeaconID sourceid, BeaconID targetid){

    if(!Beacons.contains(sourceid) || !Beacons.contains(targetid)){
        return false;
    }
    if(!is_cycle(sourceid, targetid)){
        Beacons[sourceid]->targetID = targetid;
        Beacons[targetid]->incoming_light_sources.push_back(sourceid);
        return true;
    }
    else{
        return false;
    }
}

std::vector<BeaconID> Datastructures::get_lightsources(BeaconID id){
    if(!Beacons.contains(id)){
        return std::vector<BeaconID>{NO_BEACON};
    }
    std::sort(Beacons[id]->incoming_light_sources.begin(), Beacons[id]->incoming_light_sources.end());
    return Beacons[id]->incoming_light_sources;
}


std::vector<BeaconID> Datastructures::path_outbeam(BeaconID id){

    if(!Beacons.contains(id)){
        return std::vector<BeaconID>{NO_BEACON};
    }
    std::vector<BeaconID> ids;
    ids.push_back(Beacons[id]->beaconID);
    while(true){
        BeaconID target_id = Beacons.at(id)->targetID;
        if(target_id == NO_BEACON){
            break;
        }
        else{
            id = target_id;
            ids.push_back(id);
        }
    }
    return ids;
}

std::vector<BeaconID> Datastructures::path_inbeam_longest(BeaconID id){
    std::vector<BeaconID> ids = find_longest_inbeam(id);
    return ids;
}

Color Datastructures::total_color(BeaconID id){
    std::vector<BeaconID> ids = find_all_inbeams(id);

    Color color;
    int r = 0;
    int g = 0;
    int b = 0;
    for(auto& id_ : ids){
        b = b + Beacons[id_]->color.b;
        r = r + Beacons[id_]->color.r;
        g = g + Beacons[id_]->color.g;
    }
    color.r = r/ids.size();
    color.g = g/ids.size();
    color.b = b/ids.size();

    return color;
}

bool Datastructures::add_fibre(Coord xpoint1, Coord xpoint2, Cost cost){

    // check if we already have the fibre.
    if(fibres_.contains(xpoint1)){
        for(auto& c : fibres_[xpoint1]){
            if(c.first == xpoint2){
                return false;
            }
        }
    }
    if(!fibres_.contains(xpoint1)){intersections.push_back(xpoint1);}
    if(!fibres_.contains(xpoint2)){intersections.push_back(xpoint2);}

    add_fibre_intersections_checked(xpoint1, xpoint2, cost);
    return true;
}
std::vector<Coord> Datastructures::all_xpoints(){

    std::sort(intersections.begin(), intersections.end(),[](const Coord& a, const Coord& b ){
        if(a.x != b.x){
            return a.x < b.x;
        }
        else{
            return a.y < b.y;
        }
    });
    return intersections;
}

std::vector<std::pair<Coord, Cost> > Datastructures::get_fibres_from(Coord xpoint){
    return fibres_[xpoint];
}

std::vector<std::pair<Coord, Coord> > Datastructures::all_fibres(){
    compare_coords(fibres);
    return fibres;
}

bool Datastructures::remove_fibre(Coord xpoint1, Coord xpoint2){
    if(!fibres_.contains(xpoint1) || !fibres_.contains(xpoint2)){
        return false;
    }
    else{
        auto& v1 = fibres_.at(xpoint1);
        auto& v2 = fibres_.at(xpoint2);

        // remove the fibre from datastructure fibre_
        v1.erase(std::remove_if(v1.begin(), v1.end(),
                                [&](auto& p){ return p.first == xpoint2; }),
                 v1.end());
        v2.erase(std::remove_if(v2.begin(), v2.end(),
                                [&](auto& p){ return p.first == xpoint1; }),
                 v2.end());

        // remove the pair from datastructure fibres
        fibres.erase(
            std::remove_if(fibres.begin(), fibres.end(),
                           [&](auto& p2){
                               return (p2.first == xpoint1 && p2.second == xpoint2); }),
            fibres.end());
        fibres.erase(
            std::remove_if(fibres.begin(), fibres.end(),
                           [&](auto& p2){
                               return (p2.first == xpoint2 && p2.second == xpoint1); }),
            fibres.end());

        // check if the intersection can be removed and remove it.
        if(fibres_[xpoint1].empty()){
            fibres_.erase(xpoint1);
            intersections.erase(
                std::remove(intersections.begin(), intersections.end(), xpoint1),
                intersections.end());
        }
        if(fibres_[xpoint2].empty()){
            fibres_.erase(xpoint2);
            intersections.erase(
                std::remove(intersections.begin(), intersections.end(), xpoint2),
                intersections.end());
        }
        return true;
    }
}

void Datastructures::clear_fibres()
{
    fibres_.clear();
    fibres.clear();
}

std::vector<std::pair<Coord, Cost> > Datastructures::route_any(Coord fromxpoint, Coord toxpoint)
{
    std::unordered_map<Coord, Cost, CoordHash> visited; // all already visited nodes
    std::unordered_map<Coord, Coord, CoordHash> parent;
    std::queue<Coord> q;
    q.push(fromxpoint);
    Coord current = q.front();
    bool found_route = false;
    while(!q.empty() && !found_route){
        current = q.front();
        q.pop();
        for(size_t i = 0; i < fibres_[current].size(); i++){
            Coord child = fibres_[current][i].first;
            Cost cost = fibres_[current][i].second;
            if(!visited.contains(child)){
                visited[child] = cost;
                q.push(child);
            }
            if(!parent.contains(child)){
                parent[child] = current;
            }
            if(child == toxpoint){
                found_route = true;
                break;
            }
        }


    }
    if(!found_route){
        return {};
    }
    else{
        // now lets form the route;
        std::vector<std::pair<Coord, Cost>> route;
        Coord current_ = toxpoint;
        int i;
        while(current_ != fromxpoint){

            std::pair<Coord, Cost> p = {current_, 0};
            route.push_back(p);

            current_ = parent[current_];
        }
        route.push_back({fromxpoint, 0});
        std::reverse(route.begin(), route.end());
        i = 0;
        for(auto& pair : route){
            pair.second = i;
            i++;
        }
        return route;
    }
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_least_xpoints(Coord fromxpoint, Coord toxpoint)
{
    // lets use BFS algorithm.
    std::unordered_set<Coord, CoordHash> visited;
    std::vector<std::pair<Coord, Cost>> route;
    std::unordered_map< Coord, Coord, CoordHash> cp; // child, parent
    std::queue<Coord> q;
    q.push(fromxpoint);
    bool found = false;
    Coord current;
    while(!q.empty() && !found ){
        current = q.front();
        q.pop();
        for(auto& child : fibres_[current]){
            Coord c = child.first;
            if(!visited.contains(c)){
                visited.insert(c);
                cp[c] = current;
                q.push(c);
            }
            if(c == toxpoint){
                found = true;
                break;
            }
        }
    }
    if(!found){
        return {};
    }
    Coord current_ = toxpoint;
    int i = 0;
    while(current_ != fromxpoint){

        std::pair<Coord, Cost> p = {current_, i};
        route.push_back(p);
        current_ = cp[current_];
    }
    route.push_back({fromxpoint, 0});
    std::reverse(route.begin(), route.end());
    i = 0;
    Coord to;
    Coord from;
    for(size_t j = 0; j < route.size()-1; j++){
        from = route[j].first;
        to = route[j+1].first;
        for(auto& next : fibres_[from]){
            if(next.first == to){
                i = i + next.second;
                route[j+1].second = i;
            }
        }
    }
    return route;
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_fastest(Coord fromxpoint, Coord toxpoint)
{
    // lets use dijkstra.
    std::unordered_map<Coord, Cost, CoordHash> dist_from;

    std::priority_queue<
        std::pair<Cost, Coord>,
        std::vector<std::pair<Cost, Coord>>,
        std::greater<std::pair<Cost, Coord>>
        > pq;
    std::unordered_map<Coord, Coord, CoordHash> pc;
    std::unordered_set<Coord, CoordHash> visited;

    // now lets select the fromxpoint and update its neighbour distances.
    dist_from[fromxpoint] = 0;
    pq.push({0, fromxpoint});
    std::pair<Cost, Coord> current;
    while(!pq.empty()){
        current = pq.top();
        pq.pop();
        Coord node = current.second;

        if(visited.contains(node)){
            continue;
        }
        visited.insert(node);

        if(node == toxpoint){
            break;
        }
        for(auto& to : fibres_[node]){
            Cost c1 = to.second+current.first;

            if(!dist_from.contains(to.first) || c1 < dist_from[to.first]){
                dist_from[to.first] = c1;
                pc[to.first] = node;
                pq.push({c1, to.first});
            }
        }
    }
    std::vector<std::pair<Coord, Cost>> route;
    Coord cur = toxpoint;

    if(!dist_from.contains(toxpoint)){
        return route;
    }
    else{
        while(true){
            Cost c = dist_from[cur];
            std::pair<Coord, Cost> p = {cur, c};
            route.push_back(p);
            if(cur == fromxpoint){
                break;
            }
            cur = pc[cur];
        }
        std::reverse(route.begin(), route.end());
        return route;
    }
}

std::vector<Coord> Datastructures::route_fibre_cycle(Coord startxpoint){

    std::unordered_map<Coord, Coord, CoordHash> cp;
    std::unordered_set<Coord, CoordHash> visited;
    std::queue<Coord> q;
    Coord current;
    visited.insert(startxpoint);
    q.push(startxpoint);
    bool found = false;
    Coord cycle_end;
    Coord cycle_start;

    cp[startxpoint] = NO_COORD;
    cycle_start = NO_COORD;
    cycle_end = NO_COORD;

    while(!q.empty() && !found){
        current = q.front();
        q.pop();
        for(auto& [next, c] : fibres_[current]){
            if(!visited.contains(next)){
                visited.insert(next);
                q.push(next);
                cp[next] = current;
            }
            else if(cp[current] != next){
                cycle_start = next;
                cycle_end = current;
                found = true;
                break;
            }
        }
        if(cycle_start != NO_COORD){
            break;
        }
    }
    if(cycle_start == NO_COORD){
        return {};
    }
    // path from cycle_end -> startxpoint
    std::vector<Coord> path1;
    Coord cur = cycle_end;
    while(cur != NO_COORD){
        path1.push_back(cur);
        cur = cp[cur];
    }
    std::reverse(path1.begin(), path1.end());

    // path from cycle_start -> startxpoint
    std::vector<Coord> path2;
    cur = cycle_start;
    while(cur != NO_COORD){
        path2.push_back(cur);
        cur = cp[cur];
    }
    std::reverse(path2.begin(), path2.end());

    int branch_idx = 0;
    int min_len = std::min(path1.size(), path2.size());
    for(int i = 0; i < min_len; ++i){
        if(path1[i] == path2[i]){
            branch_idx = i;
        } else {
            break;
        }
    }
    std::vector<Coord> result;

    for(size_t i = branch_idx; i < path1.size(); ++i){
        result.push_back(path1[i]);
    }

    for(int i = path2.size() - 1; i >= branch_idx; --i){
        result.push_back(path2[i]);
    }
    return result;
}

bool Datastructures::is_cycle(BeaconID sourceID, BeaconID targetID)
{
    if(sourceID == targetID ){
        return true;
    }
    else if(Beacons.at(sourceID)->targetID == NO_BEACON){
        return false;
    }
    sourceID = Beacons[sourceID]->targetID;
    return is_cycle(sourceID, targetID);
}

std::vector<BeaconID> Datastructures::find_longest_inbeam(BeaconID id){

    // lets use DFS.
    if(Beacons[id]->incoming_light_sources.empty()){
        return {id};
    }
    std::vector<BeaconID> longest_path;
    for(auto id_p : Beacons[id]->incoming_light_sources){
        auto option = find_longest_inbeam(id_p);
        if(option.size() > longest_path.size()){
            longest_path = option;
        }
    }
    longest_path.push_back(id);
    return longest_path;
}

std::vector<BeaconID> Datastructures::find_all_inbeams(BeaconID id){

    std::vector<BeaconID> ids;
    std::unordered_set<BeaconID> visited;
    std::queue<BeaconID> q;

    q.push(id);
    BeaconID current;
    visited.insert(id);

    while(!q.empty()){
        current = q.front();
        q.pop();
        ids.push_back(current);
        for(auto& incoming_to_q : Beacons[current]->incoming_light_sources){
            if(!visited.contains(incoming_to_q)){
                q.push(incoming_to_q);
                visited.insert(incoming_to_q);
            }
        }
    }
    return ids;
}

std::vector<std::pair<Coord, Coord> > Datastructures::compare_coords(std::vector<std::pair<Coord, Coord>>& coords){

    std::sort(coords.begin(), coords.end(), [](const std::pair<Coord, Coord>& a, const std::pair<Coord, Coord>& b) {
        if(a.first.x + a.first.y  != b.first.x + b.first.y) {
            return a.first.x + a.first.y < b.first.x + b.first.y;
        }
        else {
            return a.second.x + a.second.y < b.second.x + b.second.y;
        }
    });
    return coords;
}

void Datastructures::add_fibre_intersections_checked(Coord c1, Coord c2, Cost cost){

    std::pair<Coord, Coord> f = {c1, c2};
    fibres.push_back(f);
    std::pair<Coord, Cost> f1 = {c1, cost};
    std::pair<Coord, Cost> f2 = {c2, cost};
    fibres_[c2].push_back(f1);
    fibres_[c1].push_back(f2);

}

int Datastructures::calculate_brightness(Color color){
    return 3*color.r + 6*color.g + color.b;
}
