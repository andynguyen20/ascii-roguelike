#include "Game.hpp"
#include "Player.hpp"
#include "Entity.hpp"
#include "Goblin.hpp"
#include "Dungeon.hpp"
#include "Point.hpp"
#include "Archer.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
#include <array>
#include <cstddef>

Game::Game()
    : dungeon_{}, player_{}
{
    
}

void Game::print_game() 
{
    for (std::size_t position = 0; position < dungeon_.width() * dungeon_.height(); ++position) 
    {
        int row = position / dungeon_.width();
        int col = position % dungeon_.width();
        Point temp {row, col};
        if (col == 0) 
        {
            std::cout << '\n';
        }
        if (temp == player_.position())
            std::cout << static_cast<char>(player_.entity_type()) << ' ';
        else if (Entity* enemy = enemy_square(temp))
            std::cout << static_cast<char>(enemy->entity_type()) << ' ';
        else if (temp == dungeon_.exit())
            std::cout << static_cast<char>(Terrain::Exit) << ' ';
        else
        {
        auto terrain = static_cast<char>(dungeon_.current_terrain({row, col}));
        std::cout << terrain << ' ';
        }
    }
    std::cout << "\n\n";
    display_all_health();
    std::cout << "Enter action (W/A/S/D): ";
}

GameState Game::player_move(const char move)
{
    if (move != 'w' && move != 'a' && move != 's' && move != 'd')
        throw std::runtime_error{"Invalid move"};  
    auto tile_status = TileStatus::Free;
    Point player_current_position = player_.position();
    Direction direction = Direction::None;
    bool turn_consumed = false;
    switch (move) 
    {
        case 'w':
            direction = Direction::Up;
            break;
        case 'a':
            direction = Direction::Left;
            break;
        case 's':
            direction = Direction::Down;
            break;
        case 'd':   
            direction = Direction::Right;
            break;
        default: 
            break;
    }
    auto next_point = player_current_position.next_position(direction);
    tile_status = get_tile_status(next_point);
    if (tile_status == TileStatus::Free)
    {
        player_.move(next_point);
        turn_consumed = true;
    } 
    else if (tile_status == TileStatus::OccupiedByEnemy)
    {
        Enemy* attacked_enemy = enemy_square(next_point);
        attacked_enemy->take_damage(player_.attack_damage());
        turn_consumed = true;
    }
    remove_dead_enemies();
    if (player_.position() == dungeon_.exit())
        return GameState::Won;
    if (turn_consumed)
        enemy_move();
    if (player_.is_dead())
        return GameState::Lost;
    else   
        return GameState::Running;
}

void Game::start_game()
{
    while (true)
    {
        print_game();
        char input_move;
        if (!(std::cin >> input_move))
        {
            std::cout << "Input failure\n";
            return;
        }
        if (input_move == 'q')
        {
            std::cout << "You quit\n";
            return;
        }
        if (input_move != 'w' && input_move != 'a' && input_move != 's' && input_move != 'd')
        {
            std::cout << "Invalid move | W A S D\n";
            continue;
        }
        GameState game_state = player_move(input_move);
        if (game_state == GameState::Won)
        {
            print_game();
            std::cout << "You win!!!\n";
            break;
        }
        if (game_state == GameState::Lost)
        {
            std::cout << "GAME OVER\n";
            std::cout << "You have been defeated!\n";
            break;
        }
    }
}

void Game::add_enemy(const EntityType entity_type, const Point& position)
{
    static int goblin_count = 0;
    static int archer_count = 0;
    if (get_tile_status(position) != TileStatus::Free)
        throw std::runtime_error{"Not a valid square to place an enemy"};
    switch (entity_type)
    {
        case EntityType::Goblin:
        {
            std::unique_ptr<Goblin> goblin = std::make_unique<Goblin>(position);
            goblin->set_identity(++goblin_count);
            enemies_.push_back(std::move(goblin));
            break;
        }
        case EntityType::Archer:
        {
            std::unique_ptr<Archer> archer = std::make_unique<Archer>(position);
            archer->set_identity(++archer_count);
            enemies_.push_back(std::move(archer));
            break;
        }
        default:
            break;
    }
}

Enemy* Game::enemy_square(const Point& position) const
{
    for (const auto& enemy : enemies_)
    {
        if (enemy.get()->position() == position)
            return enemy.get();
    }
    return nullptr;
}

bool Game::player_square(const Point& position) const
{
    return (position == player_.position());
}

TileStatus Game::get_tile_status(const Point& position) const
{
    if (!dungeon_.is_walkable(position))
        return TileStatus::Blocked;
    if (enemy_square(position))
        return TileStatus::OccupiedByEnemy;
    if (player_square(position))
        return TileStatus::OccupiedByPlayer;
    return TileStatus::Free;
}

std::vector<Point> Game::valid_neighbours(const Point& position)
{
    // Entities can only move adjacent to the square they're on
    // so Up, Down, Left, and Right 
    std::array<Point, 4> unvalidated_neighbours {
        position.next_position(Direction::Up),
        position.next_position(Direction::Down),
        position.next_position(Direction::Left),
        position.next_position(Direction::Right)
    };
    std::vector<Point> neighbours;

    for (auto& neighbour : unvalidated_neighbours)
    {
        if (get_tile_status(neighbour) == TileStatus::Free)
        {
            neighbours.push_back(neighbour);
        }
    }
    return neighbours;
}

void Game::enemy_move()
{
    for (const auto& enemy : enemies_)
    {
        if (player_.is_dead())
        {
            return;
        }
        if (is_within_attack_range(enemy.get()))
        {
            player_.take_damage(enemy->attack_damage());
        }
        else 
        {
            std::vector<Point> enemy_valid_neighbours = valid_neighbours(enemy->position());
            Point enemy_next_point = enemy->choose_move(
                player_.position(), 
                enemy_valid_neighbours
            );
            enemy->move(enemy_next_point);
        }
    }
}

void Game::remove_dead_enemies()
{
    for (auto it = enemies_.begin(); it != enemies_.end();)
    {
        if ((*it)->is_dead())
            it = enemies_.erase(it);
        else
            ++it;
    }
}

void Game::display_player_health() const
{
    std::cout << "Player Health: ";
    std::cout << player_.current_health() << "/" << player_.max_health() << '\n';
}

void Game::display_enemy_health() const
{
    for (const auto& enemy : enemies_)
    {
        switch (enemy->entity_type())
        {
            case EntityType::Goblin:
                std::cout << "Goblin " << enemy->identity() << " Health: ";
                break;
            case EntityType::Archer:
                std::cout << "Archer " << enemy->identity() << " Health: ";
                break;
            default: 
                break;
        }
        std::cout << enemy->current_health() << "/" << enemy->max_health() << '\n';
    }
}

void Game::display_all_health() const
{
    display_enemy_health();
    display_player_health();
}

bool Game::is_within_attack_range(const Entity* attacker) const
{
    if (manhattan_distance(attacker->position(), player_.position()) <= attacker->attack_range())
        return true;
    return false;
}

