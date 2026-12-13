@api
Feature: Activity river
  In order to see what is happening
  As a space member
  I need a stream of recent activity in the space

  Background:
    Given users:
      | name      | mail                  |
      | oa_active | oa_active@example.com |
    And spaces:
      | title       | visibility |
      | River Space | public     |
    And "oa_active" is a member of the space "River Space"

  Scenario: New content shows in the space's recent activity
    Given I am logged in as "oa_active"
    When I visit the node "River Space"
    And I visit "node/add/oa-discussion-post"
    And I fill in "Title" with "Fresh topic"
    And I fill in "Body" with "Something happened."
    And I press "Publish"
    And I visit the node "River Space"
    Then I should see "oa_active created Fresh topic" in the ".view-oa-recent-activity" element


  Scenario: A user's own activity page lists what they did
    Given I am logged in as "oa_active"
    When I visit the node "River Space"
    And I visit "node/add/oa-wiki-page"
    And I fill in "Title" with "My first doc"
    And I fill in "Body" with "Hello."
    And I press "Publish"
    And I visit "user"
    And I click "Activity"
    Then I should see "My first doc"
