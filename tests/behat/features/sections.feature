@api
Feature: Sections and section access
  In order to organize a space and restrict parts of it
  As a space manager
  I need sections that can be limited to a team

  Background:
    Given users:
      | name       | mail                   |
      | oa_insider | oa_insider@example.com |
      | oa_outsider| oa_outsider@example.com|
    And spaces:
      | title       | visibility |
      | Departments | public     |
    And "oa_insider" is a member of the space "Departments"
    And "oa_outsider" is a member of the space "Departments"
    And the team "Finance team" in "Departments" has the members "oa_insider"
    And the section "Budget" in "Departments" is limited to the team "Finance team"
    And content in spaces:
      | type               | title       | space       | section | body              |
      | oa_discussion_post | Budget 2027 | Departments | Budget  | The secret budget |

  Scenario: A team member can see the restricted section and its content
    Given I am logged in as "oa_insider"
    When I visit the node "Budget"
    Then the response status code should be 200
    When I visit the node "Budget 2027"
    Then the response status code should be 200
    And I should see "The secret budget"

  Scenario: A space member outside the team cannot see the restricted section
    Given I am logged in as "oa_outsider"
    When I visit the node "Budget"
    Then the response status code should be 403
    When I visit the node "Budget 2027"
    Then the response status code should be 403

  Scenario: A space manager creates a section
    Given "oa_insider" is an administrator of the space "Departments"
    And I am logged in as "oa_insider"
    When I visit the node "Departments"
    And I visit "node/add/oa-section"
    Then I should see "Please select the type of Section you would like to create."
    When I click "Discussion Section"
    And I fill in "Title" with "Handbook"
    And I press "Publish"
    Then I should see "Section Page Handbook has been created."
